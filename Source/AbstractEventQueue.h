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
   
    AbstractEventQueue(EventIterator it, const EventIterator end);
    std::optional<MidiEvent> peek();
    std::optional<MidiEvent> remove();
    std::optional<MidiEvent> removeIfTimestampLessThanOrEqualTo(const unsigned long long timestamp);
    std::optional<MidiEvent> removeIfTimestampEqualTo(const unsigned long long timestamp);
private:
    using MatchesFunction = std::function<bool(MidiEvent)>;
    inline std::optional<MidiEvent> removeIf(MatchesFunction func);
    EventIterator m_it;
    const EventIterator m_end;
    void advanceIterator();
protected:
    virtual bool includeEvent(const MidiEvent& event) = 0;
    void advanceIfCurrentElementDoesNotMatch();
};

#endif /* AbstractEventQueue_hpp */
