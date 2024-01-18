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

AbstractMuseSampler::AbstractMuseSampler(std::shared_ptr<ISamplerLib> lib) {
    log("AbstractMuseSampler()");
    m_samplerLib = lib;
}

void AbstractMuseSampler::log(const String& message) {
    Logger::getCurrentLogger()->writeToLog("AbstractMuseSampler:" + message);
}

// <elapsed time> event 1 <elapsed time> event 2 <elapsed time> event 3 <elapsed time>

//Use Case: midi events start at non-zero time:

// render for [0, sampleTimes[0])
// add midi events for sampleTimes[0]

// render for [sampleTimes[0], sampleTimes[1])
// add midi events for sampleTimes[1]

// render for [sampleTimes[1], sampleTimes[2])
// add midi events for sampleTimes[2]
//...
//render for [sampleTimes[n], endOfBuffer)

//Use Case: midi events start at t=0
// add midi events for sampleTimes[0]

// render for [sampleTimes[0], sampleTimes[1])
// add midi events for sampleTimes[1]

// render for [sampleTimes[1], sampleTimes[2])
// add midi events for sampleTimes[2]
//...
//render for [sampleTimes[n], endOfBuffer)

//Use Case: no midi events
//render for [0, endOfBuffer)




void AbstractMuseSampler::renderNextBlock(const AudioPlayHead* playbackHead, juce::AudioBuffer<float> &outputAudio, const juce::MidiBuffer &inputMidi, int bufferStartSample, int numSamplesToAdd) {
    
    if (m_track == nullptr || m_sampler == nullptr) {
        //sampler or track has not been initialized
        return;
    }

    int currentSampleNumber=0;
    MidiBufferIterator midiIt = inputMidi.begin();
    bool isFirstIteration = true;
    do {
        
        //render samples
        int lastRenderSample;
        bool isLast = false;
        int messageTimestamp = 0;
        if (midiIt == inputMidi.end()) {
            messageTimestamp = numSamplesToAdd;
            lastRenderSample = numSamplesToAdd;
            isLast = true;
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
        
//        if (midiIt == inputMidi.end()) {
//            //break, render final block
//            break;
//        }
        
//        int nextEventTime = getSampleNumber(midiIt);
        //renderSamples(outputAudio, currentSampleNumber, nextEventTime);

        //render samples [currentSampleNumber, nextEventTime)
        currentSampleNumber = messageTimestamp;
        isFirstIteration = false;
    }
    while(true);
    //render final block
//    renderSamples(outputAudio, currentSampleNumber, numSamplesToAdd);
    
    m_currentPosition += numSamplesToAdd;

}

inline void AbstractMuseSampler::renderSamples(juce::AudioBuffer<float> &outputAudio, int startSampleIncl, int endSampleExcl) {
    
    m_samplerLib->finalizeTrack(m_sampler, m_track);
    
    ms_OutputBuffer bus;
    const int nChannels = outputAudio.getNumChannels();
    bus._num_channels = nChannels;
    float* buffer[nChannels];
    for(int i = 0; i < nChannels; i++) {
        buffer[i] = outputAudio.getWritePointer(i) + startSampleIncl;
    }
    int numSamples = endSampleExcl - startSampleIncl;
    bus._channels = buffer;
    bus._num_data_pts = numSamples;
    if (m_samplerLib->process(m_sampler, bus, numSamples) != ms_Result_OK) {
        log("Unable to process samples");
        return ;
    }
}

inline int AbstractMuseSampler::getSampleNumber(MidiBufferIterator &midiIt) {
    return (*midiIt).samplePosition;
}

inline void AbstractMuseSampler::handleNextEvent(MidiBufferIterator &midiIt) {
    MidiMessageMetadata message = *midiIt;
    midiIt++;
    int messageTimestamp = message.samplePosition;
    handleMidiEvent (nullptr, message.samplePosition, message.getMessage());
}

void inline AbstractMuseSampler::handleMidiEvent (const AudioPlayHead* playbackHead, const int sampleNumber, const MidiMessage& m)
{
    //return;
    //const int channel = m.getChannel();
    if(m.isTimeSignatureMetaEvent()) {
        m.getTimeSignatureInfo(m_timesig_numerator, m_timesig_denominator);
    }
    else if (m.isTempoMetaEvent()) {
        double secsPerQuarterNote = m.getTempoSecondsPerQuarterNote();
        m_beatsPerMinute = 60.0 / (m_timesig_denominator * secsPerQuarterNote);
    }
    else if (m.isNoteOn() || m.isNoteOff()) {
        //delegate to sub class
        this->handleMidiNoteOnNoteOff(playbackHead, sampleNumber, m);
    }
    else if (m.isAllNotesOff() || m.isAllSoundOff()) {
        if (m_sampler != nullptr) {
            m_samplerLib->allNotesOff(m_sampler);
        }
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

AbstractMuseSampler::~AbstractMuseSampler()
{
    if (!m_samplerLib || !m_sampler) {
        return;
    }

    m_samplerLib->destroy(m_sampler);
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

void AbstractMuseSampler::setCurrentPlaybackSampleRate(int numChannels, int expectedSamplesPerBlock, double sampleRate) {
    if (approximatelyEqual(sampleRate, m_sampleRate)) {
        return;
    }
    log("Setting sample rate to " + String(sampleRate));
    m_sampler = m_samplerLib->create();
    double oldSampleRate = m_sampleRate;
    m_sampleRate = sampleRate;
    
    if (m_samplerLib->initSampler(m_sampler, m_sampleRate, expectedSamplesPerBlock, numChannels) != ms_Result_OK) {
        log("Unable to init MuseSampler");
        return;
    } else {
        log("Successfully initialized sampler using sample rate " + String(sampleRate));
    }
    
    m_samplerLib->setPlaying(m_sampler, true);

    //we have created a new sampler.  If there was a track before it
    //is now invalid.
    if(m_currentInstrumentId >= 0) {
        //initialize track now that we know the sample rate
        setupTrack();
    }
    
    if (! m_samplerInitialized) {
        log("Initializing buffer");
        setBufferSize(m_bufferSize);
        m_bus._num_channels = AUDIO_CHANNELS_COUNT;
        
        m_internalBuffer[0] = m_leftChannel.data();
        m_internalBuffer[1] = m_rightChannel.data();
        m_bus._channels = m_internalBuffer.data();
        m_samplerInitialized = true;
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
    setupTrack();
}

void AbstractMuseSampler::onInstrumentChanged(const MuseSamplerInstrument& instrument) {
    log("Setting instrument to " + String(instrument.instrumentId ) + ": " + String(instrument.instrumentName));
    setSelectedInstrumentId(instrument.instrumentId);
}

void AbstractMuseSampler::setBufferSize(int size) {
    log("Setting buffer size to " + String(size));
    m_bufferSize = size;
    m_leftChannel.resize(size);
    m_rightChannel.resize(size);
    m_bus._num_data_pts = size;
}

void AbstractMuseSampler::extractOutputSamples(int startSample, int samples, AudioBuffer<float> &outputAudio)
{
    
    bool isMono = outputAudio.getNumChannels() == 1;
    
    //TBD - might be able to support double precision processing
    float* leftBuffer  = outputAudio.getWritePointer (0, startSample);
    float* rightBuffer = nullptr;
    
    if (! isMono) {
        rightBuffer = outputAudio.getWritePointer (1, startSample);
    }
    
    for (auto sampleIndex = 0; sampleIndex < samples; sampleIndex++) {
        float leftChannelValue = m_leftChannel[sampleIndex];
        float rightChannelValue = m_rightChannel[sampleIndex];

        if (isMono) {
            //for mono use the average of the sample values
            float value = (leftChannelValue + rightChannelValue) / 2.0f;
            leftBuffer[sampleIndex] += leftChannelValue;
        }
        else {
            leftBuffer[sampleIndex] += leftChannelValue;
            rightBuffer[sampleIndex] += rightChannelValue;
        }
    }
}

