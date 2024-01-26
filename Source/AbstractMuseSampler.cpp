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

/*static*/ MSELogger AbstractMuseSampler::LOGGER = MSELogger("AbstractMuseSampler", LogLevel::FINEST);

AbstractMuseSampler::AbstractMuseSampler(MuseSamplerLibHandlerPtr rawLib, std::shared_ptr<ISamplerLib> lib) {
    LOGGER.info("Calling constructor");
    m_rawSamplerLib = rawLib;
    m_samplerLib = lib;
    
}
void AbstractMuseSampler::renderNextBlock(const AudioPlayHead* playbackHead, juce::AudioBuffer<float> &outputAudio, const juce::MidiBuffer &inputMidi, int bufferStartSample, int numSamplesToAdd) {
    
    // must set the sample rate before using this!
    jassert (! exactlyEqual (m_sampleRate, 0.0));
    jassert(m_rawSamplerLib != nullptr);

    if (m_sampleRate <= 0) {
        //not initialized
        return;
    }
    if (m_track == nullptr || m_sampler == nullptr) {
        //sampler or track has not been initialized
        return;
    }
//    if(m_renderingMode == RenderingMode::NORMAL) {
//        m_samplerLib->setPosition(m_sampler, 0);
//    }
    //for now, assuming 2 channels
    //const int targetChannels = outputAudio.getNumChannels();
    
    //reset track first
//    if (m_renderingMode == RenderingMode::NORMAL) {
//        m_samplerLib->clearTrack(m_sampler, m_track);
//    }
    std::for_each (inputMidi.begin(),
                   inputMidi.cend(),
                   [&] (const MidiMessageMetadata& meta) {
                    
                        handleMidiEvent (playbackHead, meta.getMessage());
            });
    
    //if the track is not finalized there will be no sound
    m_rawSamplerLib->finalizeTrack(m_sampler, m_track);

    //resize buffer if needed
    if (numSamplesToAdd > m_bufferSize) {
        setBufferSize(numSamplesToAdd);
    }
    
    //render events
    if (m_rawSamplerLib->process(m_sampler, m_bus, numSamplesToAdd) != ms_Result_OK) {
        return ;
    }
    
    extractOutputSamples(bufferStartSample, numSamplesToAdd, outputAudio);
    
    m_currentPosition += numSamplesToAdd;
    //m_samplerLib->r
//    m_samplerLib->setPosition(m_sampler, 0);
}


void AbstractMuseSampler::handleMidiEvent (const AudioPlayHead* playbackHead, const MidiMessage& m)
{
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
        this->handleMidiNoteOnNoteOff(playbackHead, m);
    }
    else if (m.isAllNotesOff() || m.isAllSoundOff()) {
        if (m_sampler != nullptr) {
            m_rawSamplerLib->allNotesOff(m_sampler);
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
    LOGGER.info("Destructor called");
    if (!m_rawSamplerLib || !m_sampler) {
        return;
    }
    LOGGER.info("Destroying sampler");
    m_rawSamplerLib->destroy(m_sampler);
    m_sampler = nullptr;
}

void AbstractMuseSampler::onInstrumentChanged(const MuseSamplerInstrument& instrument) {
   
    if (m_sampler == nullptr) {
        return;
    }
    if (m_track != nullptr) {
        if (instrument.instrumentId == m_currentInstrumentId) {
            return;
        }
        m_rawSamplerLib->clearTrack(m_sampler, m_track);
        m_rawSamplerLib->finalizeTrack(m_sampler, m_track);
        m_rawSamplerLib->clearScore(m_sampler);
    }
    m_currentInstrumentId = instrument.instrumentId;
    void* oldTrack = m_track;

    ms_Track newTrack = m_rawSamplerLib->addTrack(m_sampler, m_currentInstrumentId);
    m_track = newTrack;
}


void AbstractMuseSampler::onArticulationsChanged(const std::unordered_set<Articulation> &articulations) {
    uint64_t result = 0;
    for(Articulation art : articulations) {
        result |= art.articulation;
    }
    m_selectedArticulations = static_cast<ms_NoteArticulation>(result);
}

void AbstractMuseSampler::setCurrentPlaybackSampleRate(double sampleRate) {
    
    LOGGER.finest("Entering setCurrentPlaybackSampleRate");
    if (approximatelyEqual(sampleRate, m_sampleRate)) {
        return;
    }
    
//    if (m_sampler == nullptr) {
//        return;
//    }
//    
    m_sampleRate = sampleRate;
    
   if (!m_samplerInitialized) {
        m_sampler = m_rawSamplerLib->create();
        m_rawSamplerLib->initLib();
        if (m_rawSamplerLib->initSampler(m_sampler, 44100.0, 512, 2) != ms_Result_OK) {
            LOGGER.error("Unable to init MuseSampler");
            return;
        } else {
            LOGGER.info("MuseSampler successfullu initialized using sample rate " + String(sampleRate));
        }
        m_rawSamplerLib->setPlaying(m_sampler, true);
        setBufferSize(m_bufferSize);
        m_bus._num_channels = AUDIO_CHANNELS_COUNT;
        
        m_internalBuffer[0] = m_leftChannel.data();
        m_internalBuffer[1] = m_rightChannel.data();
        m_bus._channels = m_internalBuffer.data();
        m_samplerInitialized = true;
   }
    LOGGER.finest("Exiting setCurrentPlaybackSampleRate");

}

void AbstractMuseSampler::setBufferSize(int size) {
    m_bufferSize = size;
    m_leftChannel.resize(size);
    m_rightChannel.resize(size);
    m_bus._num_data_pts = size;
}

void AbstractMuseSampler::extractOutputSamples(int startSample, int samples, AudioBuffer<float> &outputAudio) {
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
            float value = (leftChannelValue + rightChannelValue) / 2.0;
            leftBuffer[sampleIndex] += leftChannelValue;
        }
        else {
            leftBuffer[sampleIndex] += leftChannelValue;
            rightBuffer[sampleIndex] += rightChannelValue;
        }
    }
}

