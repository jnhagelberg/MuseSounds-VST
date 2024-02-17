//
//  NoteEventQueue.cpp
//  MUSE_SOUNDS_EXPLORER
//
//  Created by Jeff Hagelberg on 2/16/24.
//

#include "NoteEventQueue.h"

NoteEventQueue::NoteEventQueue(MidiEventIterator &eventIt, const MidiEventIterator &end) :
AbstractEventQueue(eventIt, end) {
    advanceIfCurrentElementDoesNotMatch();
}


bool NoteEventQueue::includeEvent(MidiEventPtr& event) {
    return event->noteInfo.has_value();
}
