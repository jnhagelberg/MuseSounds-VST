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


class PositionTracker {
public:
    virtual void consumeSamples(double samples, double sampleRate, PlaybackInfo & curPlaybackInfo) = 0;
    virtual double getRemainingSamples(double sampleRate, PlaybackInfo & curPlaybackInfo) = 0;
    virtual double getBeatsProcessed() = 0;
protected:
    inline double samplesToBeats(double samples, double sampleRate,  PlaybackInfo & playbackInfo) const;
    inline double beatsToSamples(double nBeats, double sampleRate, PlaybackInfo & playbackInfo) const;
};

class BeatBasedPositionTracker : public PositionTracker {
public:
    BeatBasedPositionTracker(double beatsToProcess);
    void consumeSamples(double samples, double sampleRate, PlaybackInfo & curPlaybackInfo) override;
    double getRemainingSamples(double sampleRate, PlaybackInfo & curPlaybackInfo) override;
    double getBeatsProcessed() override;
private:
    const double m_totalBeats;
    double m_remainingBeats;
};

class BeatIterator {
public:
    BeatIterator(const PlaybackInfo & startPlaybackInfo, MidiEventIterator eventIt, const MidiEventIterator end, double sampleRate);
    
    //this is used to advance to subsequent beat makers after
    //the first beat marker has been found
    void advance(double nBeats);
    void setCurrentPosition(unsigned long long nSamples);
    int getMeasureNumber();
    double getElapsedBeatsInMeasure();
    double getPreciseMeasureNumber(); // the percentage of the way we are through the current measure
    unsigned long long getSampleNumber();
    const PlaybackInfo & getCurrentPlaybackInfo();
private:
    void advance(PositionTracker & tracker);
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
