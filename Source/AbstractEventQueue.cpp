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
  
}

void AbstractEventQueue::advanceIfCurrentElementDoesNotMatch() {
    while(m_it != m_end && ! includeEvent(*m_it)) {
        m_it++;
    }
}

std::optional<MidiEvent> AbstractEventQueue::removeIfTimestampLessThanOrEqualTo(const unsigned long long timestamp) {
    MatchesFunction func = [timestamp](MidiEvent event) {
        return event.positionInSamples <= timestamp;
    };
    return removeIf(func);
}

std::optional<MidiEvent> AbstractEventQueue::removeIfTimestampEqualTo(const unsigned long long timestamp) {
    MatchesFunction func = [timestamp](MidiEvent event) {
        return event.positionInSamples == timestamp;
    };
    return removeIf(func);
}

inline std::optional<MidiEvent> AbstractEventQueue::removeIf(MatchesFunction func) {
    std::optional<MidiEvent> result = peek();
    if (! result.has_value()) {
        return result;
    }
    MidiEvent event = *result;
    if (! func(event)) {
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
    //return *m_it->second;
}

void AbstractEventQueue::advanceIterator() {
    m_it++;
    advanceIfCurrentElementDoesNotMatch();
}

std::optional<MidiEvent> AbstractEventQueue::remove() {

    MatchesFunction func = [](MidiEvent event) {
        return true;
    };
    return removeIf(func);
}
