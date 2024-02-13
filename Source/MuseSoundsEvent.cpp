//
//  MidiEvent.cpp
//  MUSE_SOUNDS_EXPLORER
//
//  Created by Jeff Hagelberg on 2/1/24.
//

#include "MuseSoundsEvent.h"
#include "Utilities.h"

MuseSoundsEvent::MuseSoundsEvent() {
    
}

NoteInfo::NoteInfo(int note, uint8 velo, int length) :
    noteNumber(note),
    velocity(velo),
lengthInSamples(length) {
    
}

NoteInfo::NoteInfo() {
    
}


MuseSoundsEvent::MuseSoundsEvent(uint64_t ts, int duration, int midiChannel, int midiNoteNumber, uint8 velo) :
    positionInSamples(ts),
    noteInfo(NoteInfo(midiNoteNumber, velo, duration)),
    channel(midiChannel) {
    
}

MuseSoundsEvent::MuseSoundsEvent(unsigned long long positionInSamples) :
    positionInSamples(positionInSamples) {
    
}

MuseSoundsEvent::MuseSoundsEvent(unsigned long long positionInSamples, NoteInfo& noteInfo) :
    positionInSamples(positionInSamples),
    noteInfo(noteInfo) {
    
}

MuseSoundsEvent::MuseSoundsEvent(unsigned long long positionInSamples, float newTempo) :
    positionInSamples(positionInSamples),
    newTempo(newTempo) {
    
}
MuseSoundsEvent::MuseSoundsEvent(unsigned long long positionInSamples, int newBeatsPerMeasure) :
    positionInSamples(positionInSamples),
    newBeatsPerMeasure(newBeatsPerMeasure) {
    
}

juce::String&  operator<< (juce::String& str, MuseSoundsEvent &event) {
    str += "timestamp = " + String(event.positionInSamples);
    if (event.newBeatsPerMeasure.has_value()) {
        str += ", newBeatsPerMeasure = " + String(*event.newBeatsPerMeasure);
    }
    if (event.newTempo.has_value()) {
        str += ", newTempo = " + String(*event.newTempo);
    }
    
    if (event.noteInfo.has_value()) {
        NoteInfo noteInfo = *event.noteInfo;
        str += ", note = " + String(noteInfo.noteNumber) + ", velo=" + (String)(noteInfo.velocity) + ", length=" + (String)(noteInfo.lengthInSamples);
    }
    return str;
}


bool MuseSoundsEvent::operator<(const MuseSoundsEvent& other) const {
    return positionInSamples <  other.positionInSamples;
}

bool MuseSoundsEvent::operator>(const MuseSoundsEvent& other) const {
    return positionInSamples >  other.positionInSamples;
}

bool MuseSoundsEvent::operator==(const MuseSoundsEvent& other) const {
    
    if (positionInSamples != other.positionInSamples) {
        return false;
    }
    
    if(newBeatsPerMeasure.has_value()) {
        if (! other.newBeatsPerMeasure.has_value()) {
            return false;
        }
        if( *newBeatsPerMeasure != *other.newBeatsPerMeasure) {
            return false;
        }
    }
    else {
        if (other.newBeatsPerMeasure.has_value()) {
            return false;
        }
    }
    
    if(newTempo.has_value()) {
        if (! other.newTempo.has_value()) {
            return false;
        }
        if(! mse::approx_equal(*newTempo, *other.newTempo)) {
            return false;
        }
    }
    else {
        if (other.newTempo.has_value()) {
            return false;
        }
    }
    
    return true;
}





