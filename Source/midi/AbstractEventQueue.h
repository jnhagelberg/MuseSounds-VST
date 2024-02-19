//
//  AbstractEventQueue.hpp
//  MUSE_SOUNDS_EXPLORER
//
//  Created by Jeff Hagelberg on 2/4/24.
//

#ifndef AbstractEventQueue_h
#define AbstractEventQueue_h

#include <stdio.h>
#include <functional>
#include "MuseSoundsEvent.h"

class AbstractEventQueue {
public:
    AbstractEventQueue(MidiEventIterator it, const MidiEventIterator end);
    MidiEventPtr peek();
    MidiEventPtr remove();
    MidiEventPtr removeIfTimestampLessThanOrEqualTo(const unsigned long long timestamp);
    MidiEventPtr removeIfTimestampEqualTo(const unsigned long long timestamp);
private:
    
    using MatchesFunction = std::function<bool(MidiEventPtr)>;
    inline MidiEventPtr removeIf(MatchesFunction func);
    MidiEventIterator m_it;
    const MidiEventIterator m_end;

    void advanceIterator();
protected:
    virtual bool includeEvent(MidiEventPtr &event) = 0;
    void advanceIfCurrentElementDoesNotMatch();
};

#endif /* AbstractEventQueue_h */
