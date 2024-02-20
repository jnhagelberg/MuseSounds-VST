//
//  MuseSoundsEventBuffer.h
//  MuseSoundsExplorer
//
//  Created by Jeff Hagelberg on 1/3/24.
//  Copyright © 2024 JUCE. All rights reserved.
//

#ifndef MuseSoundsEventBuffer_h
#define MuseSoundsEventBuffer_h

#include <JuceHeader.h>
#include "MuseSoundsEvent.h"
class MuseSoundsEventBuffer {
    
public:
    
    class Iterator {
    public:
        bool hasNext() const;
        
        /**
         * Gets the next event and removes it from the underlying buffer
         */
        MidiEventPtr getAndRemoveNext();
        
        /**
         * Gets the net event
         */
        MidiEventPtr getNext();
    private:
        friend class MuseSoundsEventBuffer;
        Iterator(MidiEventMap *values, MidiEventIterator &start, const MidiEventIterator &end);
        MidiEventMap* m_values;
        MidiEventIterator m_start;
        const MidiEventIterator m_end;
    };
    
    /**
     * Adds sn event to the buffer
     */
    void addEvent(MidiEventPtr event);
    
    /**
     * Allows iteration of events between two timestamps.
     * startTime must be < endTime
     *
     * @param startTime inclusive start time
     * @param endTime exclusive end time
     */
    MuseSoundsEventBuffer::Iterator getEvents(double startTimeInclusive, double endTimeExcusive);
    
    /**
     * Allows iteration through all of the events in the buffer.
     */
    MuseSoundsEventBuffer::Iterator iterator();
    
    int size();
    
private:
    //event list, sorted ascending by event time
    MidiEventMap m_values;
};

#endif /* MuseSoundsEventBuffer_h */
