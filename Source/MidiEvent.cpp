//
//  MidiEvent.cpp
//  MUSE_SOUNDS_EXPLORER
//
//  Created by Jeff Hagelberg on 2/1/24.
//

#include "MidiEvent.h"


//Overloads < for use in sorting
bool MidiEvent::operator<(const MidiEvent& other) const noexcept  {
    return positionInSamples <  other.positionInSamples;
}

PlaybackInfo MidiData::getPlaybackInfo(std::vector<const MidiEvent>::iterator &it, int defaultBeatsPerMeasure, float defaultTempo) {
    PlaybackInfo info;
    bool tempoFound = false;
    bool beatsPerMeasureFound = false;
    info.beatsPerMeasure = defaultBeatsPerMeasure;
    info.tempo = defaultTempo;
    while(it != events.cend()) {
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

std::vector<MidiEvent>::iterator MidiData::findLastEventBefore(unsigned long long positionInSamples) {
    std::vector<const MidiEvent>::iterator it = midiData.events.cbegin();
    
    return std::lower_bound(it, midiData.events.cend(), positionInSamples);
}

void MidiData::addEvent(MidiEvent &event) {
    
}
void MidiData::setLengthInSamples(unsigned long long length) {

}
