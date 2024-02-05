//
//  TimeSignatureEventQueue.cpp
//  MuseSoundsExplorer
//
//  Created by Jeff Hagelberg on 2/4/24.
//

#include "TimeSignatureEventQueue.h"

TimeSignatureEventQueue::TimeSignatureEventQueue(EventIterator &eventIt, const EventIterator &end) :
AbstractEventQueue(eventIt, end) {
    advanceIfCurrentElementDoesNotMatch();
}


bool TimeSignatureEventQueue::includeEvent(const MidiEvent& event) {
    return event.newBeatsPerMeasure.has_value();
}
