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
#include "MidiEvent.h"

class AbstractEventQueue {
public:
    using MidiEventPtr = std::shared_ptr<const MidiEvent>;
    //using OptMidiEventPtr = std::optional<MidiEventPtr>;
    AbstractEventQueue(EventIterator it, const EventIterator end);
    MidiEventPtr peek();
    MidiEventPtr remove();
    MidiEventPtr removeIfTimestampLessThanOrEqualTo(const unsigned long long timestamp);
    MidiEventPtr removeIfTimestampEqualTo(const unsigned long long timestamp);
private:
    
    using MatchesFunction = std::function<bool(MidiEventPtr)>;
    inline MidiEventPtr removeIf(MatchesFunction func);
    EventIterator m_it;
    const EventIterator m_end;
    
    EventIteratorNew m_itNew;
    const EventIterator m_endNew;

    void advanceIterator();
protected:
    virtual bool includeEvent(MidiEventPtr &event) = 0;
    void advanceIfCurrentElementDoesNotMatch();
};

#endif /* AbstractEventQueue_hpp */
