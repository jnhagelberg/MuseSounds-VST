//
//  MidiData.cpp
//  UnitTestRunner
//
//  Created by Jeff Hagelberg on 2/4/24.
//

#include "MidiData.h"

EventIterator MidiData::cend() {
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
std::optional<EventIterator> MidiData::findLastEventBefore(unsigned long long positionInSamples) {
    
   // MidiEvent temp(positionInSamples);
   // EventIterator it = std::lower_bound(m_events.begin(), m_events.end(), temp);
    //try something like this to avoid allocating unnecessary object:
    //        []( const unsigned long long value, const MidiEvent& event) {
    //            return event.positionInSamples < value;
    //        });

    EventIterator it = std::lower_bound(m_events.begin(), m_events.end(), positionInSamples,
                [](const std::shared_ptr< const MidiEvent> info, unsigned long long positionInSamples)
                {
                    return info->positionInSamples < positionInSamples;
                });
    
    if (it == m_events.begin()) {
        return std::optional<EventIterator>();
    }
    //iterator is pointing to the item at the position, if there is one
    //decrease the iterator to get the item before it;
    it--;
    return it;

}

std::shared_ptr<BeatIterator> MidiData::getBeatIterator(PlaybackInfo & defaults) {
    EventIterator begin = m_events.begin();
    const EventIterator end = m_events.end();
    return std::make_shared<BeatIterator>(defaults, begin, end, m_sampleRate);
}

void MidiData::addEvent(std::shared_ptr<MidiEvent> event) {
    m_events.push_back(event);
}

void MidiData::addEvent(MidiEvent &event) {
    //m_events.insert{(event->timestampInSamples, event});
    m_events.push_back(std::make_shared<MidiEvent>(event));
}
