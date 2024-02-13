//
//  BeatIterator.hpp
//  UnitTestRunner
//
//  Created by Jeff Hagelberg on 2/4/24.
//

#ifndef BeatIterator_h
#define BeatIterator_h

#include <stdio.h>
#include "MuseSoundsEvent.h"
#include "PlaybackInfo.h"
#include "NonNoteEventEventQueue.h"

class BeatIterator {
public:
    BeatIterator(PlaybackInfo startPlaybackInfo, MidiEventIterator eventIt, const MidiEventIterator end, double sampleRate);
    
    //this is used to advance to subsequent beat makers after
    //the first beat marker has been found
    void advance(double nBeats);
    
    int getMeasureNumber();
    double getPreciseMeasureNumber(); // the percentage of the way we are through the current measure
    unsigned long long getSampleNumber();
    const PlaybackInfo & getCurrentPlaybackInfo();
private:
    double samplesToBeats(double nSamples);
    double beatsToSamples(double nBeats);
    MuseSoundsEvent findEffectiveLastEventAtTimestamp(unsigned long long sampleNumber);
    double m_sampleRate;
    double m_currentSampleNumber;
    unsigned int m_currentMeasureNumber; //1 is first measure number
    double m_elapsedBeatsInMeasure; //0 at beginning of measure
    PlaybackInfo m_curPlaybackInfo;
    inline int getSamplesPerBeat();
    NonNoteEventEventQueue m_nonNoteEventQueue;
};


#endif /* BeatIterator_hpp */
