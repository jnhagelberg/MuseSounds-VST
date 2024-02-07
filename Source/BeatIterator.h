//
//  BeatIterator.hpp
//  UnitTestRunner
//
//  Created by Jeff Hagelberg on 2/4/24.
//

#ifndef BeatIterator_h
#define BeatIterator_h

#include <stdio.h>
#include "MidiEvent.h"
#include "PlaybackInfo.h"
#include "TimeSignatureEventQueue.h"

//class NoteEventQueue : public AbstractEventQueue {
//protected:
//    virtual bool includeEvent(const MidiEvent& event);
//};

class BeatIterator {
public:
    BeatIterator(PlaybackInfo startPlaybackInfo, EventIterator eventIt, const EventIterator end, double sampleRate);
    
    //this is used to advance to subsequent beat makers after
    //the first beat marker has been found
    void advance(float nBeats);
    
    int getMeasureNumber();
    double getPreciseMeasureNumber(); // the percentage of the way we are through the current measure
    unsigned long long getSampleNumber();
    const PlaybackInfo & getCurrentPlaybackInfo();
private:
    std::optional<MidiEvent> findLastTimeSignatureEventWithTimestampLessThanOrEqualTo(unsigned long long sampleNumber);
    void advanceToNextTempoEvent(EventIterator &it);
    double m_sampleRate;
    unsigned long long m_currentSampleNumber;
    unsigned int m_currentMeasureNumber; //1 is first measure number
    double m_elapsedBeatsInMeasure; //0 at beginning of measure
    EventIterator m_it;
    const EventIterator m_end;
    PlaybackInfo m_curPlaybackInfo;
    inline int getSamplesPerBeat();
    TimeSignatureEventQueue m_timeSignatureEventQueue;
};


#endif /* BeatIterator_hpp */
