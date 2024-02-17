//
//  TimeSignatureEventQueue.cpp
//  MuseSoundsExplorer
//
//  Created by Jeff Hagelberg on 2/4/24.
//

#include "NonNoteEventQueue.h"

NonNoteEventQueue::NonNoteEventQueue(MidiEventIterator &eventIt, const MidiEventIterator &end) :
AbstractEventQueue(eventIt, end) {
    advanceIfCurrentElementDoesNotMatch();
}


bool NonNoteEventQueue::includeEvent(MidiEventPtr& event) {
    return event->newBeatsPerMeasure.has_value() ||
           event->newTempo.has_value();
}
