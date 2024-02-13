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

AbstractEventQueue::OptMidiEventPtr AbstractEventQueue::removeIfTimestampLessThanOrEqualTo(const unsigned long long timestamp) {
    MatchesFunction func = [timestamp](AbstractEventQueue::MidiEventPtr event) {
        return event->positionInSamples <= timestamp;
    };
    return removeIf(func);
}

AbstractEventQueue::OptMidiEventPtr AbstractEventQueue::removeIfTimestampEqualTo(const unsigned long long timestamp) {
    MatchesFunction func = [timestamp](MidiEventPtr event) {
        return event->positionInSamples == timestamp;
    };
    return removeIf(func);
}

inline AbstractEventQueue::OptMidiEventPtr AbstractEventQueue::removeIf(MatchesFunction func) {
    OptMidiEventPtr result = peek();
    if (! result.has_value()) {
        return result;
    }
    MidiEventPtr event = *result;
    if (! func(event)) {
        OptMidiEventPtr empty;
        return empty;
    }
    advanceIterator();
    return event;
}

AbstractEventQueue::OptMidiEventPtr AbstractEventQueue::peek() {
    if (m_it == m_end) {
        OptMidiEventPtr empty;
        return empty;
    }
    return *m_it;
    //return *m_it->second;
}

void AbstractEventQueue::advanceIterator() {
    m_it++;
    advanceIfCurrentElementDoesNotMatch();
}

AbstractEventQueue::OptMidiEventPtr AbstractEventQueue::remove() {

    MatchesFunction func = [](MidiEventPtr event) {
        return true;
    };
    return removeIf(func);
}
