/*
 * Copyright (C) 2024 Jeffrey N. Hagelberg
 *
 * Based on Juce Synthesizer example
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 3 as
 * published by the Free Software Foundation.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#include "AbstractMuseSampler.h"
#include "Utilities.h"


/*static*/ MSELogger AbstractMuseSampler::LOGGER = MSELogger("AbstractMuseSampler", LogLevel::INFO);

AbstractMuseSampler::AbstractMuseSampler(std::shared_ptr<ISamplerLib> lib) {
    LOGGER.finest("AbstractMuseSampler()");
    LOGGER.fine("Creating sampler: " + mse::int_to_hex(this));
    
    m_samplerLib = lib;
}


AbstractMuseSampler::~AbstractMuseSampler() {

    LOGGER.fine("Destroying sampler: " + mse::int_to_hex(this));
    destroyCurrentSampler();
}

void AbstractMuseSampler::destroyCurrentSampler() {
    if (!m_samplerLib) {
        return;
    }
    if(m_sampler != nullptr) {
        if (m_track != nullptr) {
            m_samplerLib->clearTrack(m_sampler, m_track);
            m_samplerLib->finalizeTrack(m_sampler, m_track);
            m_track = nullptr;
        }
        m_samplerLib->setPlaying(m_sampler, false);
        m_samplerLib->clearScore(m_sampler);
        m_samplerLib->destroy(m_sampler);
        m_sampler = nullptr;
    }
}

void AbstractMuseSampler::setRenderMode(RenderMode mode) {
    
    if (mode == RenderMode::OFFLINE) {
        LOGGER.info("Entering OFFLINE mode");
    }
    else {
        LOGGER.info("Entering REALTIME mode");
    }
    m_renderMode = mode;
    
    if (! m_sampler || ! m_samplerLib) {
        return;
    }
    
//    if (mode != RenderMode::OFFLINE && m_offlineModeStarted) {
//        m_samplerLib->stopOfflineMode(m_sampler);
//        m_offlineModeStarted = false;
//    }
}


void AbstractMuseSampler::renderEventsAtCorrectTimes(juce::AudioBuffer<float> &outputAudio, const juce::MidiBuffer &inputMidi, int numSamplesToAdd) {
    int currentSampleNumber=0;
    MidiBufferIterator midiIt = inputMidi.begin();
    
    bool isFirstIteration = true;
    do {
        
        //render samples
        int lastRenderSample;
        int messageTimestamp = 0;
        if (midiIt == inputMidi.end()) {
            messageTimestamp = numSamplesToAdd;
            lastRenderSample = numSamplesToAdd;
        }
        else {
            messageTimestamp = getSampleNumber(midiIt);
            lastRenderSample = messageTimestamp;
        }
        //always render if this is not the first iteration
        //if it is the first iteration, render if there are no midi events
        //or the first event happens at t > 0
        if (! isFirstIteration || midiIt == inputMidi.end() || messageTimestamp > 0) {
            renderSamples(outputAudio, currentSampleNumber, lastRenderSample);
        }
        
        if (midiIt == inputMidi.end()) {
            break;
        }
        handleNextEvent(midiIt);
        
        //handle other midi events with same timestamp
        while(midiIt != inputMidi.end() && getSampleNumber(midiIt) == messageTimestamp) {
            handleNextEvent(midiIt);
        }
        

        //render samples [currentSampleNumber, nextEventTime)
        currentSampleNumber = messageTimestamp;
        isFirstIteration = false;
    }
    while(true);

}

void AbstractMuseSampler::renderEventsAtCurrentTime(juce::AudioBuffer<float> &outputAudio, const juce::MidiBuffer &inputMidi, int numSamplesToAdd) {
    MidiBufferIterator midiIt = inputMidi.begin();
    
    while(midiIt != inputMidi.end()) {
        handleNextEvent(midiIt);
    }
    renderSamples(outputAudio, 0, numSamplesToAdd);
}


void AbstractMuseSampler::renderNextBlock(const AudioPlayHead* playbackHead, juce::AudioBuffer<float> &outputAudio, const juce::MidiBuffer &inputMidi, int numSamplesToAdd) {
    
    if (m_track == nullptr || m_sampler == nullptr) {
        //sampler or track has not been initialized
        return;
    }

    LOGGER.info("Rendering " + String(numSamplesToAdd) + " samples.  Samples in buffer=" + String(outputAudio.getNumSamples()));
    int64_t currentTimeInSamples = -1;
    if (playbackHead != nullptr) {
        Optional<juce::AudioPlayHead::PositionInfo> optPosition = playbackHead->getPosition();
        if (optPosition.hasValue()) {
            juce::AudioPlayHead::PositionInfo position = *optPosition;
            Optional<int64_t> optTimeInSamples = position.getTimeInSamples();
            if (optTimeInSamples.hasValue()) {
                currentTimeInSamples = *optTimeInSamples;
                LOGGER.info("Current Time in Samples= " + String(currentTimeInSamples));
            }
        }
        if (! inputMidi.isEmpty() && currentTimeInSamples >= 0 && std::abs(currentTimeInSamples - m_currentPosition) > 30) {
            LOGGER.info("Playback position was manually changed to " + String(currentTimeInSamples));
            if (m_renderMode == RenderMode::REALTIME) {
                processManualPlaybackPositionChange();
            }
        }
        m_currentPosition = currentTimeInSamples;
    }
//    if (m_renderMode == RenderMode::OFFLINE) {
//        m_samplerLib->setCurrentPosition(m_sampler, m_currentPosition);
//    }
    if (inputMidi.getNumEvents() > 0) {
        LOGGER.info("Adding " + String(inputMidi.getNumEvents()) + " events from " + String(inputMidi.getFirstEventTime()) + " to " + String(inputMidi.getLastEventTime()));
    }
    //renderEventsAtCurrentTime(outputAudio, inputMidi, numSamplesToAdd);
    renderEventsAtCorrectTimes(outputAudio, inputMidi, numSamplesToAdd);

    m_samplesProcessed += numSamplesToAdd;
    if(currentTimeInSamples >= 0) {
        m_currentPosition = currentTimeInSamples + numSamplesToAdd;
    }
    else {
        m_currentPosition += numSamplesToAdd;
    }
}

inline void AbstractMuseSampler::renderSamples(juce::AudioBuffer<float> &outputAudio, int startSampleIncl, int endSampleExcl) {

    m_samplerLib->finalizeTrack(m_sampler, m_track);

    ms_OutputBuffer bus;
    int nChannels = outputAudio.getNumChannels();
    if (nChannels > 2) {
        LOGGER.error("Attempting to use " + (String)nChannels + " output channels");
        nChannels = 2;
    }
    
    bus._num_channels = nChannels;
   // float* buffer[2]; //we support at most 2 channels
   // for(int i = 0; i < nChannels; i++) {
   //     buffer[i] = outputAudio.getWritePointer(i, startSampleIncl);
    //}
    int numSamples = endSampleExcl - startSampleIncl;
    //bus._channels = buffer;
    bus._num_data_pts = numSamples;
    LOGGER.info("Rendering " + String(numSamples) + " samples : [" + String(m_currentPosition + startSampleIncl) + "," + String(m_currentPosition + endSampleExcl) + ") at position " + String(m_samplesProcessed + startSampleIncl));
    LOGGER.info("Buffer size = " + String(outputAudio.getNumSamples()) + ".  Channels=" + String(outputAudio.getNumChannels()));
//   if (m_renderMode == RenderMode::REALTIME) {
    

    std::vector<float> m_leftChannel;
    std::vector<float> m_rightChannel;
    m_leftChannel.resize(numSamples);
    m_rightChannel.resize(numSamples);
    std::array<float*, 2> m_internalBuffer;
    
    bus._channels = m_internalBuffer.data();

    m_internalBuffer[0] = m_leftChannel.data();
    m_internalBuffer[1] = m_rightChannel.data();
    
    if (m_samplerLib->process(m_sampler, bus, m_currentPosition + startSampleIncl) != ms_Result_OK) {
        LOGGER.error("Unable to process realtime samples");
        return ;
    }
    
    //extract output samples
    for (int sampleIndex = 0; sampleIndex < numSamples; ++sampleIndex) {
        //int offset = sampleIndex * m_bus._num_channels;

        for (int audioChannelIndex = 0; audioChannelIndex < bus._num_channels; ++audioChannelIndex) {
            float sample = bus._channels[audioChannelIndex][sampleIndex];
            outputAudio.setSample(audioChannelIndex, sampleIndex + startSampleIncl, sample);
            //LOGGER.info("Channel " + String(audioChannelIndex) + " Sample " + String(sampleIndex) + ": " + String(sample));
        }
    }
//    if (nChannels > 0) {
//        for(int i = 0; i < numSamples; i++) {
//            // LOGGER.info("Sample " + String(i) + ": " + String(buffer[0][i]));
//            int idx = startSampleIncl + i;
//            if (idx < outputAudio.getNumSamples()) {
//                float sample = outputAudio.getSample(0 , idx);
//                LOGGER.info("Sample " + String(i) + ": " + String(sample));
//            }
//            else {
//                LOGGER.error("Invalid index: " + String(i));
//            }
//        }
//    }
    
//    }
//    else {
//        if (m_samplerLib->processOffline(m_sampler, bus) != ms_Result_OK) {
//            LOGGER.error("Unable to process offline samples");
//            return ;
//        }
//    }
}

inline int AbstractMuseSampler::getSampleNumber(MidiBufferIterator &midiIt) {

    return (*midiIt).samplePosition;
}

inline void AbstractMuseSampler::handleNextEvent(MidiBufferIterator &midiIt) {

    MidiMessageMetadata message = *midiIt;
    midiIt++;
    handleMidiEvent (message.samplePosition, message.getMessage());
}

void inline AbstractMuseSampler::handleMidiEvent(const int sampleNumber, const MidiMessage& m) {
    
    if(m.isTimeSignatureMetaEvent()) {
        m.getTimeSignatureInfo(m_timesig_numerator, m_timesig_denominator);
    }
    else if (m.isTempoMetaEvent()) {
        double secsPerQuarterNote = m.getTempoSecondsPerQuarterNote();
        m_beatsPerMinute = 60.0 / (m_timesig_denominator * secsPerQuarterNote);
    }
    else if (m.isNoteOn() || m.isNoteOff()) {
        //delegate to sub class
        this->handleMidiNoteOnNoteOff(sampleNumber, m);
    }
    else if (m.isAllNotesOff() || m.isAllSoundOff()) {
        if (m_sampler != nullptr) {
            m_samplerLib->allNotesOff(m_sampler);
        }
    }
    if (m.isSustainPedalOn()) {
        this->handleSustainOnEvent(sampleNumber);
    }
    else if (m.isSustainPedalOff()) {
        this->handleSustainOffEvent(sampleNumber);
    }
    else if (m.isPitchWheel()) {
        //TODO
    }
    else if (m.isAftertouch()) {
        //TODO
    }
    else if (m.isChannelPressure()) {
        //TODO
    }
    else if (m.isController())
    {
        //TODO
    }
    else if (m.isProgramChange())
    {
        //TODO
    }
}

void AbstractMuseSampler::setArticulationEnabled(Articulation articulation, bool enabled) {
 
    uint64_t artAsInt64 = static_cast<uint64_t>(articulation.articulation);
    if (enabled) {
        setCurrentArticulationFromInt64(getCurrentArticulationAsInt64() | artAsInt64);
    }
    else {
        setCurrentArticulationFromInt64(getCurrentArticulationAsInt64() & ~artAsInt64);
    }
}

inline void AbstractMuseSampler::setCurrentArticulationFromInt64(uint64_t  value) {

    m_selectedArticulations = static_cast<ms_NoteArticulation>(value);
}

inline uint64_t AbstractMuseSampler::getCurrentArticulationAsInt64() const {
    return static_cast<uint64_t>(m_selectedArticulations);
}

bool AbstractMuseSampler::isArticulationEnabled(Articulation articulation)  const {

    return (static_cast<uint64_t>(m_selectedArticulations) & articulation.articulation) != 0;
}

void AbstractMuseSampler::onArticulationsChanged(const std::unordered_set<Articulation> &articulations) {

    uint64_t result = 0;
    for(Articulation art : articulations) {
        result |= art.articulation;
    }
    m_selectedArticulations = static_cast<ms_NoteArticulation>(result);
}


void AbstractMuseSampler::setCurrentPlaybackSampleRate(int numChannels, int maxSamplesPerBlock, double sampleRate) {
    //return;
    if (approximatelyEqual(sampleRate, m_sampleRate) &&
        maxSamplesPerBlock == m_maxSamplesPerBlock &&
        numChannels == m_channels) {
        return;
    }
 
    if(m_sampler != nullptr) {
        destroyCurrentSampler();
    }
    m_maxSamplesPerBlock = maxSamplesPerBlock;
    m_channels = numChannels;
    m_currentPosition = 0;

    m_sampleRate = sampleRate;
    LOGGER.info("Setting Num Channels=" + String(numChannels));
    LOGGER.info("Setting maxSamplesPerBlock=" + String(maxSamplesPerBlock));
    LOGGER.info("Setting sampleRate=" + String(sampleRate));
    

    m_sampler = m_samplerLib->create();
    if (m_samplerLib->initSampler(m_sampler, m_sampleRate, maxSamplesPerBlock, numChannels) != ms_Result_OK) {
        LOGGER.error("Unable to init MuseSampler");
        return;
    } else {
        LOGGER.fine("Successfully initialized sampler using sample rate " + String(sampleRate));
    }

    m_samplerLib->setPlaying(m_sampler, true);
    m_samplerLib->setCurrentPosition(m_sampler, 0);
    m_samplesProcessed = 0;
//    if (m_renderMode == RenderMode::OFFLINE) {
//        m_samplerLib->startOfflineMode(m_sampler, m_sampleRate);
//        m_offlineModeStarted = true;
//    }
    
    //we have created a new sampler.  If there was a track before it
    //is now invalid.
    if(m_currentInstrumentId >= 0) {
        //initialize track now that we know the sample rate
        setupTrack();
    }
}

int AbstractMuseSampler::getSelectedInstrumentId() const {
    return m_currentInstrumentId;
}

bool AbstractMuseSampler::isTrackInitialized() const {
    return m_track != nullptr;
}

bool AbstractMuseSampler::isSamplerInitialized() const {
    return m_sampler != nullptr;
}

void AbstractMuseSampler::setupTrack() {

    if (m_track != nullptr) {
        m_samplerLib->clearTrack(m_sampler, m_track);
        m_samplerLib->finalizeTrack(m_sampler, m_track);
        m_samplerLib->clearScore(m_sampler);
    }
    m_track = m_samplerLib->addTrack(m_sampler, m_currentInstrumentId);
}


void AbstractMuseSampler::setSelectedInstrumentId(int instrumentId) {

    if(instrumentId == m_currentInstrumentId) {
        //nothing to do
        return;
    }
    m_currentInstrumentId = instrumentId;
    if (m_sampler == nullptr) {
        //cannot set up track -- sampler has not bee initialized.
        //defer initialization to when the sample rate is set
        return;
    }
    LOGGER.fine("Setting instrument id to " + String(instrumentId ));
    setupTrack();
}

void AbstractMuseSampler::onInstrumentChanged(const MuseSamplerInstrument& instrument) {

    LOGGER.fine("Setting instrument to " + String(instrument.instrumentId ) + ": " + String(instrument.instrumentName));
    setSelectedInstrumentId(instrument.instrumentId);
}


