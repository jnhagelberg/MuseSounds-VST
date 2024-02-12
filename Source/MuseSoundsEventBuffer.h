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
    
    typedef std::multimap<double,std::shared_ptr<const MuseSoundsEvent>, std::less<double>> event_map;
    typedef event_map::iterator event_map_it;
    
    class Iterator {
    public:
        bool hasNext() const;
        
        /**
         * Gets the next event and removes it from the underlying buffer
         */
        std::shared_ptr<const MuseSoundsEvent> getAndRemoveNext();
        
        /**
         * Gets the net event
         */
        std::shared_ptr<const MuseSoundsEvent> getNext();
    private:
        friend class MuseSoundsEventBuffer;
        Iterator(event_map *values, event_map_it &start, const event_map_it &end);
        event_map* m_values;
        event_map_it m_start;
        const event_map_it m_end;
    };
    
    /**
     * Adds sn event to the buffer
     */
    void addEvent(std::shared_ptr<const MuseSoundsEvent> event);
    
    /**
     * Allows iteration of events between two timestamps.
     * startTime must be < endTime
     *
     * @param startTime inclusive start time
     * @param endTime exclusive end time
     */
    MuseSoundsEventBuffer::Iterator getEvents(double startTime, double endTime);
    
    /**
     * Allows iteration through all of the events in the buffer.
     */
    MuseSoundsEventBuffer::Iterator iterator();
    
    int size();
    
private:
    //event list, sorted ascending by event time
    event_map m_values;
};

#endif /* MuseSoundsEventBuffer_h */
