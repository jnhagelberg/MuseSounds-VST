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
#include "NonNoteEventQueue.h"
#include "BeatIteratorAdvanceStrategy.h"



class BeatIterator {
public:
    BeatIterator(const PlaybackInfo & startPlaybackInfo, MidiEventIterator eventIt, const MidiEventIterator end, double sampleRate);
    
    //this is used to advance to subsequent beat makers after
    //the first beat marker has been found
    void advanceUsingBeats(double nBeats);
    void advanceUsingSamples(double nSamples);
    void advanceUsingQuarterNotes(double quarterNotes);
    int getMeasureNumber();
    double getElapsedQuarterNotesInMeasure();
    double getElapsedBeatsInMeasure();
    double getPreciseMeasureNumber(); // the percentage of the way we are through the current measure
    unsigned long long getSampleNumber();
    const PlaybackInfo & getCurrentPlaybackInfo();
    
private:
    void advance(BeatIteratorAdvanceStrategy & strategy);
    inline void advanceBeats(double nBeats);
    inline double beatsToSamples(double nBeats) const;
    inline double samplesToBeats(double samples) const;
    MuseSoundsEvent findEffectiveLastEventAtTimestamp(unsigned long long sampleNumber);
    double m_sampleRate;
    double m_currentSampleNumber;
    unsigned int m_currentMeasureNumber; //1 is first measure number
    double m_elapsedBeatsInMeasure; //0 at beginning of measure
    PlaybackInfo m_curPlaybackInfo;
    inline int getSamplesPerBeat();
    NonNoteEventQueue m_nonNoteEventQueue;
};


#endif /* BeatIterator_hpp */
