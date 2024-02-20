//
//  MuseSoundsEventBuffer.cpp
//  MuseSoundsExplorer
//
//  Created by Jeff Hagelberg on 1/4/24.
//  Copyright © 2024 JUCE. All rights reserved.
//

#include <stdio.h>
#include "MuseSoundsEventBuffer.h"


void MuseSoundsEventBuffer::addEvent(MidiEventPtr event) {
    m_values.insert({event->positionInSamples, event});
}

int MuseSoundsEventBuffer::size() {
    return m_values.size();
}

MuseSoundsEventBuffer::Iterator::Iterator(MidiEventMap *values,MidiEventIterator &start, const MidiEventIterator &end) : m_values(values), m_start(start), m_end(end) {

}

MuseSoundsEventBuffer::Iterator MuseSoundsEventBuffer::getEvents(double startTime, double endTime) {
    jassert(startTime < endTime);
    MidiEventIterator startIt = m_values.lower_bound(startTime);
    MidiEventIterator endIt = m_values.lower_bound(endTime);
    MuseSoundsEventBuffer::Iterator result =  MuseSoundsEventBuffer::Iterator(&m_values, startIt, endIt);
    return result;
}

MuseSoundsEventBuffer::Iterator MuseSoundsEventBuffer::iterator() {
    MidiEventIterator start = m_values.begin();
    const MidiEventIterator end = m_values.end();
    return MuseSoundsEventBuffer::Iterator(&m_values, start, end);
}

bool MuseSoundsEventBuffer::Iterator::hasNext() const {
    return m_start != m_end;
}
    
MidiEventPtr MuseSoundsEventBuffer::Iterator::getNext() {
    jassert(hasNext());
    MidiEventPtr result =  m_start->second;
    m_start++;
    return result;
}
    
MidiEventPtr MuseSoundsEventBuffer::Iterator::getAndRemoveNext() {
    MidiEventPtr result =  m_start->second;
    m_start = m_values->erase(m_start);
    return result;
}
