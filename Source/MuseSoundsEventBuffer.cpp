//
//  MuseSoundsEventBuffer.cpp
//  MuseSoundsExplorer
//
//  Created by Jeff Hagelberg on 1/4/24.
//  Copyright © 2024 JUCE. All rights reserved.
//

#include <stdio.h>
#include "MuseSoundsEventBuffer.h"


void MuseSoundsEventBuffer::addEvent(std::shared_ptr<const MuseSoundsEvent> event) {
    m_values.insert({event->timestampInSamples, event});
}

int MuseSoundsEventBuffer::size() {
    return m_values.size();
}

MuseSoundsEventBuffer::Iterator::Iterator(event_map *values,event_map_it &start, const event_map_it &end) : m_values(values), m_start(start), m_end(end) {

}

MuseSoundsEventBuffer::Iterator MuseSoundsEventBuffer::getEvents(double startTime, double endTime) {
    jassert(startTime < endTime);
    event_map_it startIt = m_values.lower_bound(startTime);
    event_map_it endIt = m_values.lower_bound(endTime);
    MuseSoundsEventBuffer::Iterator result =  MuseSoundsEventBuffer::Iterator(&m_values, startIt, endIt);
    return result;
}

MuseSoundsEventBuffer::Iterator MuseSoundsEventBuffer::iterator() {
    event_map_it start = m_values.begin();
    const event_map_it end = m_values.end();
    return MuseSoundsEventBuffer::Iterator(&m_values, start, end);
}

bool MuseSoundsEventBuffer::Iterator::hasNext() const {
    return m_start != m_end;
}
    
std::shared_ptr<const MuseSoundsEvent> MuseSoundsEventBuffer::Iterator::getNext() {
    std::shared_ptr<const MuseSoundsEvent> result =  m_start->second;
    m_start++;
    return result;
}
    
std::shared_ptr<const MuseSoundsEvent> MuseSoundsEventBuffer::Iterator::getAndRemoveNext() {
    std::shared_ptr<const MuseSoundsEvent> result =  m_start->second;
    m_start = m_values->erase(m_start);
    return result;
}
