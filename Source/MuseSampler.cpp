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

#include "MuseSampler.h"

MuseSampler::MuseSampler(MuseSamplerLibHandlerPtr lib) {
    m_samplerLib = lib;
}

void MuseSampler::renderNextBlock(AudioBuffer<float> &outputAudio, const MidiBuffer &inputMidi, int bufferStartSample, int numSamplesToAdd) {
    // must set the sample rate before using this!
    jassert (! exactlyEqual (m_sampleRate, 0.0));
    jassert(m_samplerLib != nullptr);
   // jassert(m_sampler != nullptr);
   // jassert(m_track != nullptr);
    if (m_track == nullptr || m_sampler == nullptr) {
        //sampler or track has not been initialized
        return;
    }
    m_samplerLib->setPosition(m_sampler, bufferStartSample);
    //for now, assuming 2 channels
    //const int targetChannels = outputAudio.getNumChannels();
    
    //reset track first
    m_samplerLib->clearTrack(m_sampler, m_track);
    std::for_each (inputMidi.begin(),
                   inputMidi.cend(),
                   [&] (const MidiMessageMetadata& meta) {
                        handleMidiEvent (meta.getMessage());
            });
    
    m_samplerLib->finalizeTrack(m_sampler, m_track);
    //resize buffer if needed
    if (numSamplesToAdd > m_bufferSize) {
        setBufferSize(numSamplesToAdd);
    }
    
    //render events
    if (m_samplerLib->process(m_sampler, m_bus, numSamplesToAdd) != ms_Result_OK) {
        return ;
    }
    
    extractOutputSamples(bufferStartSample, numSamplesToAdd, outputAudio);
    
    m_currentPosition += numSamplesToAdd;
    //m_samplerLib->r
//    m_samplerLib->setPosition(m_sampler, 0);
}


void MuseSampler::handleMidiEvent (const MidiMessage& m)
{
    const int channel = m.getChannel();
    if(m.isTimeSignatureMetaEvent()) {
        m.getTimeSignatureInfo(m_timesig_numerator, m_timesig_denominator);
    }
    if (m.isTempoMetaEvent()) {
        double secsPerQuarterNote = m.getTempoSecondsPerQuarterNote();
        m_beatsPerMinute = 60.0 / (m_timesig_denominator * secsPerQuarterNote);
    }
    if (m.isNoteOn()) {
        
        //TBD: does this logic need to be moved to the processing of NOTE OFF?
        
        int voice = channel;
        int centsOffset = 0;
        long long noteEventId = 0;
        long long durationBeats = 8;
        
        double messageTimestamp = m.getTimeStamp(); //number of audio sammples from the start of the buffer
        
        const int MICROSECONDS_PER_SECOND = 1000000;
        const int SECONDS_PER_MINUTE  = 60;
        long long durationForSamplerLib = durationBeats * SECONDS_PER_MINUTE * MICROSECONDS_PER_SECOND / m_beatsPerMinute;
        long long timestampForSamplerLib = messageTimestamp * MICROSECONDS_PER_SECOND / m_sampleRate; //duration of note in microseconds
        
        int midiNoteNumber = m.getNoteNumber();
        float velocity = m.getVelocity();
        m_samplerLib->addDynamicsEvent(m_sampler, m_track, timestampForSamplerLib, velocity);
        
        if (!m_samplerLib->addNoteEvent(
                    m_sampler,
                    m_track,
                    voice,
                    timestampForSamplerLib,
                    durationForSamplerLib,
                    midiNoteNumber,
                    m_beatsPerMinute,
                    centsOffset,
                    m_selectedArticulations,
                    noteEventId)) {
                std::cerr << "Unable to add event for track";
            } else {
                std::cerr << "Successfully added note event, id: " << noteEventId
                       << ", pitch: " << midiNoteNumber
                       << ", timestamp: " << timestampForSamplerLib
                       << ", duration: " <<durationForSamplerLib
                << ", articulations flag: " << m_selectedArticulations << "\n";
            }
    }
    else if (m.isNoteOff()) {
        //TODO
    }
    else if (m.isAllNotesOff() || m.isAllSoundOff()) {
        //TODO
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

MuseSampler::~MuseSampler()
{
    if (!m_samplerLib || !m_sampler) {
        return;
    }

    m_samplerLib->destroy(m_sampler);
}

void MuseSampler::onInstrumentChanged(const MuseSamplerInstrument& instrument) {
   
    if (m_track != nullptr) {
        if (instrument.instrumentUniqueId == m_currentInstrumentId) {
            return;
        }
        m_samplerLib->clearTrack(m_sampler, m_track);
    }
    m_currentInstrumentId = instrument.instrumentUniqueId;
    m_track = m_samplerLib->addTrack(m_sampler, m_currentInstrumentId);
}


void MuseSampler::onArticulationsChanged(const std::vector<Articulation> &articulations) {
    uint64_t result = 0;
    for(Articulation art : articulations) {
        result |= art.articulation;
    }
    m_selectedArticulations = static_cast<ms_NoteArticulation>(result);
}

void MuseSampler::setCurrentPlaybackSampleRate(double sampleRate) {
    if (approximatelyEqual(sampleRate, m_sampleRate)) {
        return;
    }
    
    m_sampleRate = sampleRate;
    
    if (!m_sampler) {
        m_sampler = m_samplerLib->create();
        
        if (m_samplerLib->initSampler(m_sampler, m_sampleRate, RENDER_STEP, AUDIO_CHANNELS_COUNT) != ms_Result_OK) {
            std::cerr << "Unable to init MuseSampler" << "\n";
            return;
        } else {
            std::cerr << "Successfully initialized sampler" << "\n";
        }
        m_samplerLib->setPlaying(m_sampler, true);
        m_samplerLib->setPosition(m_sampler, 0);
        setBufferSize(m_bufferSize);
        m_bus._num_channels = AUDIO_CHANNELS_COUNT;
     
        
        m_internalBuffer[0] = m_leftChannel.data();
        m_internalBuffer[1] = m_rightChannel.data();
        m_bus._channels = m_internalBuffer.data();
    }
}

void MuseSampler::setBufferSize(int size) {
    m_bufferSize = size;
    m_leftChannel.resize(size);
    m_rightChannel.resize(size);
    m_bus._num_data_pts = size;
}

void MuseSampler::extractOutputSamples(int startSample, int samples, AudioBuffer<float> &outputAudio)
{
    auto* leftBuffer  = outputAudio.getWritePointer (0, startSample);
    auto* rightBuffer = outputAudio.getWritePointer (1, startSample);
    
    for (auto sampleIndex = 0; sampleIndex < samples; ++sampleIndex) {
        float leftChannelValue = m_leftChannel[sampleIndex];
        float rightChannelValue = m_rightChannel[sampleIndex];
        leftBuffer[sampleIndex] += leftChannelValue;
        rightBuffer[sampleIndex] += rightChannelValue;
    }
}

