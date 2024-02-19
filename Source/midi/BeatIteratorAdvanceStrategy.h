//
//  AdvanceBeatsStrategy.hpp
//  MUSE_SOUNDS_EXPLORER
//
//  Created by Jeff Hagelberg on 2/13/24.
//

#ifndef BeatIteratorAdvanceStrategy_h
#define BeatIteratorAdvanceStrategy_h

#include "PlaybackInfo.h"

#include <stdio.h>

class BeatIteratorAdvanceStrategy {
public:
    virtual void recordSamplesProcessed(double samples, double sampleRate, PlaybackInfo & curPlaybackInfo) = 0;
    virtual double getRemainingSamples(double sampleRate, PlaybackInfo & curPlaybackInfo) = 0;
    virtual void endCurrentBeat(PlaybackInfo & curPlaybackInfo) = 0;
};

class AdvanceUsingBeatsStrategy : public BeatIteratorAdvanceStrategy {
public:
    AdvanceUsingBeatsStrategy(double beatsToProcess);
    void recordSamplesProcessed(double samples, double sampleRate, PlaybackInfo & curPlaybackInfo) override;
    double getRemainingSamples(double sampleRate, PlaybackInfo & curPlaybackInfo) override;
    void endCurrentBeat(PlaybackInfo & curPlaybackInfo) override;
private:
    double m_remainingBeats;
};

class AdvanceUsingSamplesStrategy : public BeatIteratorAdvanceStrategy {
public:
    AdvanceUsingSamplesStrategy(double samplesToProcess);
    void recordSamplesProcessed(double samples, double sampleRate, PlaybackInfo & curPlaybackInfo) override;
    double getRemainingSamples(double sampleRate, PlaybackInfo & curPlaybackInfo) override;
    void endCurrentBeat(PlaybackInfo & curPlaybackInfo) override;
private:
    double m_remainingSamples;
};

class AdvanceUsingQuarterNoteStrategy : public BeatIteratorAdvanceStrategy {
public:
    AdvanceUsingQuarterNoteStrategy(double quarterNotesToProcess);
    void recordSamplesProcessed(double samples, double sampleRate, PlaybackInfo & curPlaybackInfo) override;
    double getRemainingSamples(double sampleRate, PlaybackInfo & curPlaybackInfo) override;
    void endCurrentBeat(PlaybackInfo & curPlaybackInfo) override;
private:
    double m_remainingQuarterNotes;
    inline double quarterNotesToSamples(double qNotes, double sampleRate, PlaybackInfo &playbackInfo) const;
    inline double samplesToQuarterNotes(double samples, double sampleRate, PlaybackInfo &playbackInfo) const;

};

#endif /* BeatIteratorAdvanceStrategy_h */
