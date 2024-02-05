//
//  TimeSignatureEventQueue.hpp
//  MuseSoundsExplorer
//
//  Created by Jeff Hagelberg on 2/4/24.
//

#ifndef TimeSignatureEventQueue_h
#define TimeSignatureEventQueue_h

#include "AbstractEventQueue.h"
#include <stdio.h>

class TimeSignatureEventQueue : public AbstractEventQueue {
public:
    TimeSignatureEventQueue(EventIterator &eventIt, const EventIterator &end);
protected:
    virtual bool includeEvent(const MidiEvent& event) override;
};


#endif /* TimeSignatureEventQueue_h */
