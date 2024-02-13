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

AbstractEventQueue::MidiEventPtr AbstractEventQueue::removeIfTimestampLessThanOrEqualTo(const unsigned long long timestamp) {
    MatchesFunction func = [timestamp](AbstractEventQueue::MidiEventPtr event) {
        return event->positionInSamples <= timestamp;
    };
    return removeIf(func);
}

AbstractEventQueue::MidiEventPtr AbstractEventQueue::removeIfTimestampEqualTo(const unsigned long long timestamp) {
    MatchesFunction func = [timestamp](MidiEventPtr event) {
        return event->positionInSamples == timestamp;
    };
    return removeIf(func);
}

inline AbstractEventQueue::MidiEventPtr AbstractEventQueue::removeIf(MatchesFunction func) {
    MidiEventPtr result = peek();
    if (result == nullptr) {
        return result;
    }
    if (! func(result)) {
        return nullptr;
    }
    advanceIterator();
    return result;
}

AbstractEventQueue::MidiEventPtr AbstractEventQueue::peek() {
    if (m_it == m_end) {
        return nullptr;
    }
    return *m_it;
    //return *m_it->second;
}

void AbstractEventQueue::advanceIterator() {
    m_it++;
    advanceIfCurrentElementDoesNotMatch();
}

AbstractEventQueue::MidiEventPtr AbstractEventQueue::remove() {

    MatchesFunction func = [](MidiEventPtr) {
        return true;
    };
    return removeIf(func);
}
