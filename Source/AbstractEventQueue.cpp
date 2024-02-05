//
//  AbstractEventQueue.cpp
//  MUSE_SOUNDS_EXPLORER
//
//  Created by Jeff Hagelberg on 2/4/24.
//

#include "AbstractEventQueue.h"


AbstractEventQueue::AbstractEventQueue(EventIterator it, const EventIterator end) :
m_it(it),
m_end(end) {
    advanceIfCurrentElementDoesNotMatch();
}



void AbstractEventQueue::advanceIfCurrentElementDoesNotMatch() {
    while(m_it != m_end && ! includeEvent(*m_it)) {
        m_it++;
    }
}

std::optional<MidiEvent> AbstractEventQueue::removeIfBefore(unsigned long long timestamp) {
    std::optional<MidiEvent> result = peek();
    if (! result.has_value()) {
        return result;
    }
    MidiEvent event = *result;
    if (event.positionInSamples > timestamp) {
        std::optional<MidiEvent> empty;
        return empty;
    }
    advanceIterator();
    return event;
}
std::optional<MidiEvent> AbstractEventQueue::peek() {
    if (m_it == m_end) {
        std::optional<MidiEvent> empty;
        return empty;
    }
    return *m_it;
}

void AbstractEventQueue::advanceIterator() {
    m_it++;
    advanceIfCurrentElementDoesNotMatch();
}
std::optional<MidiEvent> AbstractEventQueue::remove() {

    std::optional<MidiEvent> result = peek();
    if (! result.has_value()) {
        return result;
    }
    MidiEvent event = *result;
    advanceIterator();
    return event;
}
