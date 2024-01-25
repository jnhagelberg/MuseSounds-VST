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

RealTimeMuseSampler::RealTimeMuseSampler(MuseSamplerLibHandlerPtr rawLib, std::shared_ptr<ISamplerLib> lib) : AbstractMuseSampler{rawLib, lib} {
    
}

RealTimeMuseSampler::~RealTimeMuseSampler() {
    
}

void RealTimeMuseSampler::handleMidiNoteOnNoteOff(const AudioPlayHead* playbackHead, const juce::MidiMessage& message) {
    int midiNoteNumber = message.getNoteNumber();
    float velocity = message.getFloatVelocity();

    if (message.isNoteOn()) {

        ms_AuditionStartNoteEvent_2 auditionEvent;
        auditionEvent._articulation = m_selectedArticulations;
        auditionEvent._dynamics = velocity;
        auditionEvent._pitch = midiNoteNumber;
        auditionEvent._offset_cents = 0;
        bool result = m_rawSamplerLib->startAuditionNote(m_sampler, m_track, auditionEvent);
        if (result) {
            std::cerr << "Started audition event" << "\n";
        }
        else {
            std::cerr << "Unable to start audition event" << "\n";
            
        }
    }
    if (message.isNoteOff()) {
        ms_AuditionStopNoteEvent event;
        event._pitch = midiNoteNumber;
        ms_Result result = m_rawSamplerLib->stopAuditionNote(m_sampler, m_track, event);
        
        if(result == ms_Result::ms_Result_OK) {
            std::cerr << "Stopped audition event" << "\n";
        }
        else {
            std::cerr << "Unable to stop audition event" << result << "\n";
        }
    }
}

