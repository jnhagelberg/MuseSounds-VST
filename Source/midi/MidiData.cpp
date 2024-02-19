//
//  MidiData.cpp
//  UnitTestRunner
//
//  Created by Jeff Hagelberg on 2/4/24.
//

#include "MidiData.h"

MidiEventIterator MidiData::cend() {
    return m_events.end();
}

void MidiData::setSampleRate(double sampleRate) {
    m_sampleRate = sampleRate;
}
/*
PlaybackInfo MidiData::getPlaybackInfo(std::optional<EventIterator> &optIt, PlaybackInfo & defaults) {
    
    if (! optIt.has_value()) {
        return defaults;
    }
    EventIterator it = *optIt;
    PlaybackInfo info;
    bool tempoFound = false;
    bool beatsPerMeasureFound = false;
    info.beatsPerMeasure = defaults.beatsPerMeasure;;
    info.tempo = defaults.tempo;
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
*/

uint64_t MidiData::getLastEventTimestamp() {
    MidiEventIterator last = m_events.end();
    if (last == m_events.begin()) {
        return 0;
    }
    last--;
    return last->second->positionInSamples;
}

std::optional<MidiEventIterator> MidiData::findLastEventBefore(unsigned long long positionInSamples) {
    
    MidiEventIterator it = m_events.lower_bound(positionInSamples);
    if (it == m_events.begin()) {
        return std::optional<MidiEventIterator>();
    }
    //iterator is pointing to the item at the position, if there is one
    //decrease the iterator to get the item before it;
    it--;
    return it;

}

std::shared_ptr<BeatIterator> MidiData::getBeatIterator(const PlaybackInfo & defaults) {
    MidiEventIterator begin = m_events.begin();
    const MidiEventIterator end = m_events.end();
    return std::make_shared<BeatIterator>(defaults, begin, end, m_sampleRate);
}

std::shared_ptr<NoteEventQueue> MidiData::getNoteEvents() {
    MidiEventIterator begin = m_events.begin();
    const MidiEventIterator end = m_events.end();
    return std::make_shared<NoteEventQueue>(begin, end);
}

void MidiData::addEvent(std::shared_ptr<MuseSoundsEvent> event) {
    m_events.insert({event->positionInSamples, event});
}

void MidiData::addEvent(MuseSoundsEvent &event) {
    addEvent(std::make_shared<MuseSoundsEvent>(event));
}
