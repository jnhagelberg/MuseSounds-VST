//
//  NoteEventQueue.hpp
//  MUSE_SOUNDS_EXPLORER
//
//  Created by Jeff Hagelberg on 2/16/24.
//

#ifndef NoteEventQueue_h
#define NoteEventQueue_h

#include <stdio.h>
#include "AbstractEventQueue.h"

class NoteEventQueue : public AbstractEventQueue {
public:
    NoteEventQueue(MidiEventIterator &eventIt, const MidiEventIterator &end);
protected:
    virtual bool includeEvent(MidiEventPtr& event) override;
};

#endif /* NoteEventQueue_h */
