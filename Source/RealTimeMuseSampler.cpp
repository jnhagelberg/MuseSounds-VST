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

RealTimeMuseSampler::RealTimeMuseSampler(std::shared_ptr<ISamplerLib> lib) : AbstractMuseSampler{lib} {
    
}

RealTimeMuseSampler::~RealTimeMuseSampler() {
    
}

void RealTimeMuseSampler::handleMidiNoteOnNoteOff(const AudioPlayHead* playbackHead, const int sampleNumber, const juce::MidiMessage& message) {
    int midiNoteNumber = message.getNoteNumber();
    float velocity = message.getFloatVelocity();
  
    if(message.isNoteOnOrOff()) {
//        int64_t overallPosition = sampleNumber;
//        if (playbackHead != nullptr) {
//            Optional<AudioPlayHead::PositionInfo> posInfoOpt = playbackHead->getPosition();
//            if (posInfoOpt.hasValue()) {
//                Optional<uint64_t> timeInSamples = posInfoOpt->getTimeInSamples();
//                if (timeInSamples.hasValue()) {
//                    overallPosition += *timeInSamples;
//                }
//            }
//        }
//        m_samplerLib->setPosition(m_sampler, overallPosition);
    }
//    int absolutePosition = playbackHead->g
    //m_samplerLib->setPosition(
    
    if (message.isNoteOn() && message.getVelocity() > 0) {

        ms_AuditionStartNoteEvent_2 auditionEvent;
        auditionEvent._articulation = m_selectedArticulations;
        auditionEvent._dynamics = velocity;
        auditionEvent._pitch = midiNoteNumber;
        auditionEvent._offset_cents = 0;
        bool result = m_samplerLib->startAuditionNote(m_sampler, m_track, auditionEvent);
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
        ms_Result result = m_samplerLib->stopAuditionNote(m_sampler, m_track, event);
        
        if(result == ms_Result::ms_Result_OK) {
            std::cerr << "Stopped audition event" << "\n";
        }
        else {
            std::cerr << "Unable to stop audition event" << result << "\n";
        }
    }
}

