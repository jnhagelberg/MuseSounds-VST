//
//  AdvanceBeatsStrategy.cpp
//  MUSE_SOUNDS_EXPLORER
//
//  Created by Jeff Hagelberg on 2/13/24.
//

#include "BeatIteratorAdvanceStrategy.h"

AdvanceUsingBeatsStrategy::AdvanceUsingBeatsStrategy(double beatsToProcess) :
    m_totalBeats(beatsToProcess),
    m_remainingBeats(beatsToProcess) {
    
}

inline double BeatIteratorAdvanceStrategy::samplesToBeats(double nSamples, double sampleRate, PlaybackInfo & playbackInfo) const {
    return nSamples * playbackInfo.tempo / (60.0 * sampleRate);
}

inline double BeatIteratorAdvanceStrategy::beatsToSamples(double nBeats, double sampleRate, PlaybackInfo & playbackInfo) const {
    return nBeats * 60.0 * sampleRate / playbackInfo.tempo;
}

void AdvanceUsingBeatsStrategy::recordSamplesProcessed(double samples, double sampleRate, PlaybackInfo & curPlaybackInfo) {
    m_remainingBeats -= samplesToBeats(samples, sampleRate, curPlaybackInfo);
}

void AdvanceUsingBeatsStrategy::endCurrentBeat() {
    m_remainingBeats = std::floor(m_remainingBeats);
}

double AdvanceUsingBeatsStrategy::getRemainingSamples(double sampleRate, PlaybackInfo & curPlaybackInfo) {
    return beatsToSamples(m_remainingBeats, sampleRate, curPlaybackInfo);
}

double AdvanceUsingBeatsStrategy::getBeatsProcessed() {
    return m_totalBeats;
}

AdvanceUsingSamplesStrategy::AdvanceUsingSamplesStrategy(double samplesToProcess) :
    m_remainingSamples(samplesToProcess),
    m_totalBeats(0) {
    
}

void AdvanceUsingSamplesStrategy::recordSamplesProcessed(double samples, double sampleRate, PlaybackInfo & curPlaybackInfo) {
    m_remainingSamples -= samples;
    m_totalBeats += samplesToBeats(samples, sampleRate, curPlaybackInfo);
    
}

double AdvanceUsingSamplesStrategy::getRemainingSamples(double sampleRate, PlaybackInfo & curPlaybackInfo) {
    return m_remainingSamples;
}

double AdvanceUsingSamplesStrategy::getBeatsProcessed() {
    return m_totalBeats;
}

void AdvanceUsingSamplesStrategy::endCurrentBeat() {
    //nothign to do
}
