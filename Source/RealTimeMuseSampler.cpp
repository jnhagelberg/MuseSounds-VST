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

#include "RealTimeMuseSampler.h"
#include "Utilities.h"
/* static */ MSELogger RealTimeMuseSampler::LOGGER = MSELogger("RealTimeMuseSampler", LogLevel::FINE);

RealTimeMuseSampler::RealTimeMuseSampler(std::shared_ptr<ISamplerLib> lib) :
    AbstractMuseSampler{lib} {
}

RealTimeMuseSampler::~RealTimeMuseSampler() {
    
}

void RealTimeMuseSampler::handleMidiNoteOnNoteOff(const AudioPlayHead* playbackHead, const int sampleNumber, const juce::MidiMessage& message) {
    int midiNoteNumber = message.getNoteNumber();
    float velocity = message.getFloatVelocity();
  
    
    if (message.isNoteOn() && message.getVelocity() > 0) {

        ms_AuditionStartNoteEvent_2 auditionEvent;
        auditionEvent._articulation = m_selectedArticulations;
        auditionEvent._dynamics = velocity;
        auditionEvent._pitch = midiNoteNumber;
        auditionEvent._offset_cents = 0;
        bool result = m_samplerLib->startAuditionNote(m_sampler, m_track, auditionEvent);
        if (result) {
            LOGGER.fine("Started audition event in sampler " + mse::int_to_hex(m_sampler) + " on track " + mse::int_to_hex(m_track));
        }
        else {
            LOGGER.error("Unable to start audition event on track " + mse::int_to_hex(m_track));
        }
    }
    if (message.isNoteOff()) {
        ms_AuditionStopNoteEvent event;
        event._pitch = midiNoteNumber;
        ms_Result result = m_samplerLib->stopAuditionNote(m_sampler, m_track, event);
        
        if(result == ms_Result::ms_Result_OK) {
            LOGGER.fine("Stopped audition event in sampler " + mse::int_to_hex(m_sampler) + " on track " + mse::int_to_hex(m_track));

        }
        else {
            LOGGER.error("Unable to stop audition event on track " + mse::int_to_hex(m_track));
        }
    }
}

