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

class NonNoteEventEventQueue : public AbstractEventQueue {
public:
    NonNoteEventEventQueue(MidiEventIterator &eventIt, const MidiEventIterator &end);
protected:
    virtual bool includeEvent(MidiEventPtr& event) override;
};


#endif /* TimeSignatureEventQueue_h */
