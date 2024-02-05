//
//  MidiEvent.cpp
//  MUSE_SOUNDS_EXPLORER
//
//  Created by Jeff Hagelberg on 2/1/24.
//

#include "MidiEvent.h"
#include "Utilities.h"
MidiEvent::MidiEvent() {
    
}

MidiEvent::MidiEvent(unsigned long long positionInSamples) :
    positionInSamples(positionInSamples) {
    
}

MidiEvent::MidiEvent(unsigned long long positionInSamples, NoteInfo& noteInfo) :
    positionInSamples(positionInSamples),
    noteInfo(noteInfo) {
    
}

MidiEvent::MidiEvent(unsigned long long positionInSamples, float newTempo) :
    positionInSamples(positionInSamples),
    newTempo(newTempo) {
    
}
MidiEvent::MidiEvent(unsigned long long positionInSamples, int newBeatsPerMeasure) :
    positionInSamples(positionInSamples),
    newBeatsPerMeasure(newBeatsPerMeasure) {
    
}



bool MidiEvent::operator<(const MidiEvent& other) const {
    return positionInSamples <  other.positionInSamples;
}

bool MidiEvent::operator==(const MidiEvent& other) const {
    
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





