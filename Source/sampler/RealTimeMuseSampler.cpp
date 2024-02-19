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
#include "../utils/Utilities.h"
/* static */ MSELogger RealTimeMuseSampler::LOGGER = MSELogger("RealTimeMuseSampler", LogLevel::OFF);

RealTimeMuseSampler::RealTimeMuseSampler(std::shared_ptr<ISamplerLib> lib) :
    AbstractMuseSampler{lib} {
    clearActiveNoteCounter();

 }


void RealTimeMuseSampler::clearActiveNoteCounter() {
    for(int i = 0; i < 127; i++) {
        m_activeNoteCounter[i] = 0;
    }
}
RealTimeMuseSampler::~RealTimeMuseSampler() {
    
}

void RealTimeMuseSampler::handleSustainOnEvent(const int sampleNumber) {
    LOGGER.fine("Processing sustain ON event at sample " + String(sampleNumber));
    //I could not get the MuseSounds pedal on/off events to work
    //correctly.  For now, sustain is manually implemented
    m_sustainOn = true;
}

void RealTimeMuseSampler::handleSustainOffEvent(const int sampleNumber) {
    LOGGER.fine("Processing sustain OFF event st sample " + String(sampleNumber));
    for(int note : m_sustainedNotes) {
        turnOffNote(sampleNumber, note);
    }
    m_sustainedNotes.clear();
    m_sustainOn = false;
}

void RealTimeMuseSampler::processManualPlaybackPositionChange() {
    handleSustainOffEvent(0);
    clearActiveNoteCounter();
}

void RealTimeMuseSampler::turnOffNote(int sampleNumber, int midiNoteNumber) {
    ms_AuditionStopNoteEvent event;
    event._pitch = midiNoteNumber;
    if (m_activeNoteCounter[midiNoteNumber] > 0) {
        return;
    }
    m_activeNoteCounter[midiNoteNumber]=0;
    ms_Result result = m_samplerLib->stopAuditionNote(m_sampler, m_track, event);
    

    if(result == ms_Result::ms_Result_OK) {
        if (LOGGER.isFineEnabled()) {
            String noteName = MidiMessage::getMidiNoteName(midiNoteNumber, false, true, 3);
            LOGGER.fine("Stopped audition event for note " + noteName + " at sample " + String(sampleNumber) + " in sampler " + mse::int_to_hex(m_sampler) + " on track " + mse::int_to_hex(m_track));
        };

    }
    else {
        LOGGER.error("Unable to stop audition event on track " + mse::int_to_hex(m_track));
    }
}


void RealTimeMuseSampler::handleMidiNoteOnNoteOff(const int sampleNumber, const juce::MidiMessage& message) {
    
    int midiNoteNumber = message.getNoteNumber();
    if(midiNoteNumber < 0 || midiNoteNumber > 127) {
        return;
    }
    float velocity = message.getFloatVelocity();
  
    
    if (message.isNoteOn() && message.getVelocity() > 0) {

        ms_AuditionStartNoteEvent_2 auditionEvent;
        auditionEvent._articulation = m_selectedArticulations;
        auditionEvent._dynamics = velocity;
        auditionEvent._pitch = midiNoteNumber;
        auditionEvent._offset_cents = 0;
        bool result = m_samplerLib->startAuditionNote(m_sampler, m_track, auditionEvent);
        if (result) {
            if (LOGGER.isFineEnabled()) {
                String noteName = MidiMessage::getMidiNoteName(midiNoteNumber, false, true, 3);
                LOGGER.fine("Started audition event for note " + noteName + " at sample number " + String(sampleNumber) + " in sampler " + mse::int_to_hex(m_sampler) + " on track " + mse::int_to_hex(m_track));
            }
        }
        else {
            LOGGER.error("Unable to start audition event on track " + mse::int_to_hex(m_track));
        }
        //note is no longer being sustained
        m_sustainedNotes.erase(midiNoteNumber);
        
        m_activeNoteCounter[midiNoteNumber]++;
    }
    if ((message.isNoteOff() || message.getVelocity() == 0)) {
        m_activeNoteCounter[midiNoteNumber]--;
        if (m_sustainOn) {
            //do not turn note off yet.  Wait for sustain pedal to be released
            m_sustainedNotes.insert(midiNoteNumber);
        }
        else {
            turnOffNote(sampleNumber, midiNoteNumber);
        }
    }
}



