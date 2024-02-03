//
//  MidiEvent.cpp
//  MUSE_SOUNDS_EXPLORER
//
//  Created by Jeff Hagelberg on 2/1/24.
//

#include "MidiEvent.h"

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

BeatIterator MidiData::getBeatIterator(unsigned long long positionInSamples, int defaultBeatsPerMeasure, float defaultTempo) {
 
  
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
        if( std::abs(*newTempo - *other.newTempo) > .00000001) {
            return false;
        }
    }
    else {
        if (other.newBeatsPerMeasure.has_value()) {
            return false;
        }
    }
    
    return true;
}


EventIterator MidiData::cend() {
    return m_events.cend();
}

PlaybackInfo MidiData::getPlaybackInfo(EventIterator &it, int defaultBeatsPerMeasure, float defaultTempo) {
    PlaybackInfo info;
    bool tempoFound = false;
    bool beatsPerMeasureFound = false;
    info.beatsPerMeasure = defaultBeatsPerMeasure;
    info.tempo = defaultTempo;
    while(it != m_events.cend()) {
        MidiEvent event = *it;
        if (event.newBeatsPerMeasure.has_value()) {
            info.beatsPerMeasure = *event.newBeatsPerMeasure;
            beatsPerMeasureFound = true;
        }
        if (event.newTempo.has_value()) {
            info.tempo = *event.newTempo;
            tempoFound = true;
        }
        if (tempoFound && beatsPerMeasureFound) {
            return info;
        }
        it--;
    }
    return info;
}

EventIterator MidiData::findLastEventBefore(unsigned long long positionInSamples) {
    
    MidiEvent temp(positionInSamples);
//    EventIterator it = std::upper_bound(m_events.cbegin(), m_events.cend(), temp,
//        []( const unsigned long long value, const MidiEvent& event) {
//            return event.positionInSamples < value;
//        });
    
    EventIterator it = std::upper_bound(m_events.begin(), m_events.end(), temp);
    EventIterator it2 = std::lower_bound(m_events.begin(), m_events.end(), temp);
    return it;
    if (it == m_events.cend() || it->positionInSamples < positionInSamples) {
        return it;
    }
    return  m_events.cend();
}

void MidiData::addEvent(MidiEvent &event) {
    m_events.push_back(event);
}

void MidiData::setLengthInSamples(unsigned long long length) {
    m_lengthInSamples = length;
}
