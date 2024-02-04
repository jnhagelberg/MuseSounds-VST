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
        if (other.newTempo.has_value()) {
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

std::optional<EventIterator> MidiData::findLastEventBefore(unsigned long long positionInSamples) {
    
    MidiEvent temp(positionInSamples);
    EventIterator it2 = std::lower_bound(m_events.begin(), m_events.end(), temp);
    //try something like this to avoid allocating unnecessary object:
    //        []( const unsigned long long value, const MidiEvent& event) {
    //            return event.positionInSamples < value;
    //        });

    if (it2 == m_events.begin()) {
        return std::optional<EventIterator>();
    }
    //iterator is pointing to the item at the position, if there is one
    //decrease the iterator to get the item before it;
    it2--;
    return it2;

}

void MidiData::addEvent(MidiEvent &event) {
    m_events.push_back(event);
}

void MidiData::setLengthInSamples(unsigned long long length) {
    m_lengthInSamples = length;
}
