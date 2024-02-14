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
    virtual double getBeatsProcessed() = 0;
    virtual void endCurrentBeat() = 0;
protected:
    inline double samplesToBeats(double samples, double sampleRate,  PlaybackInfo & playbackInfo) const;
    inline double beatsToSamples(double nBeats, double sampleRate, PlaybackInfo & playbackInfo) const;
};

class AdvanceUsingBeatsStrategy : public BeatIteratorAdvanceStrategy {
public:
    AdvanceUsingBeatsStrategy(double beatsToProcess);
    void recordSamplesProcessed(double samples, double sampleRate, PlaybackInfo & curPlaybackInfo) override;
    double getRemainingSamples(double sampleRate, PlaybackInfo & curPlaybackInfo) override;
    double getBeatsProcessed() override;
    void endCurrentBeat() override;
private:
    const double m_totalBeats;
    double m_remainingBeats;
};

class AdvanceUsingSamplesStrategy : public BeatIteratorAdvanceStrategy {
public:
    AdvanceUsingSamplesStrategy(double samplesToProcess);
    void recordSamplesProcessed(double samples, double sampleRate, PlaybackInfo & curPlaybackInfo) override;
    double getRemainingSamples(double sampleRate, PlaybackInfo & curPlaybackInfo) override;
    double getBeatsProcessed() override;
    void endCurrentBeat() override;
private:
    double m_totalBeats;
    double m_remainingSamples;
};

#endif /* BeatIteratorAdvanceStrategy_h */
