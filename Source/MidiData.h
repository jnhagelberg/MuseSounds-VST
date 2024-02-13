//
//  MidiData.hpp
//  UnitTestRunner
//
//  Created by Jeff Hagelberg on 2/4/24.
//

#ifndef MidiData_h
#define MidiData_h

#include <stdio.h>
#include "MidiEvent.h"
#include "PlaybackInfo.h"
#include "BeatIterator.h"

class MidiData {
public:

    
    //used for drawing ruler marks.  Gets beat iterator starting at time 0
    std::shared_ptr<BeatIterator> getBeatIterator(PlaybackInfo &defaults);
    
    //used to determine tempo and time signature at a given position
    std::optional<EventIterator> findLastEventBefore(unsigned long long positionInSamples);
    
    EventIterator cend();
    //float getSamplesPerBeat(unsigned long long positionInSamples);
    //float getMeasureNumber(unsigned long long positionInSamples);
    //unsigned long long getSamples(float measureNumber); //should use sparingly, get sample numbers incrementally
    void addEvent(MidiEvent &event);
    void addEvent(std::shared_ptr<MidiEvent> event);
   // void setLengthInSamples(unsigned long long);
    void setSampleRate(double sampleRate);
    
    /**
        Expected flow:
            (1) determine number of samples corresponding to scrollbar start
            (2) draw ruler marks:
                get beat iterator for specified number of samples, advance until reach end of visible region
            (3) draw midi events:
                - get events that start before current number of samples but are still playing at start sample render them
                - get events whose start time is in the range of the scrollbar.  Render those
     */
    
private:
    //used to determine the initial tempo and time signature at a given position (ie the start of the visible midi area)
    //PlaybackInfo getPlaybackInfo(std::optional<EventIterator> &currentPosition, PlaybackInfo& defaults);
    double m_sampleRate;
    //unsigned long long m_lengthInSamples;

    //events must be in order by position
    MidiEventMap m_eventsNew;
    EventVector m_events;

};

#endif /* MidiData_hpp */
