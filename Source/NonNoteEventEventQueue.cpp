//
//  TimeSignatureEventQueue.cpp
//  MuseSoundsExplorer
//
//  Created by Jeff Hagelberg on 2/4/24.
//

#include "NonNoteEventEventQueue.h"

NonNoteEventEventQueue::NonNoteEventEventQueue(MidiEventIterator &eventIt, const MidiEventIterator &end) :
AbstractEventQueue(eventIt, end) {
    advanceIfCurrentElementDoesNotMatch();
}


bool NonNoteEventEventQueue::includeEvent(MidiEventPtr& event) {
    return event->newBeatsPerMeasure.has_value() ||
           event->newTempo.has_value();
}
