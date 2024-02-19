//
//  AdvanceBeatsStrategy.cpp
//  MUSE_SOUNDS_EXPLORER
//
//  Created by Jeff Hagelberg on 2/13/24.
//

#include "BeatIteratorAdvanceStrategy.h"
#include "../utils/Utilities.h"
#include <algorithm>

AdvanceUsingBeatsStrategy::AdvanceUsingBeatsStrategy(double beatsToProcess) :
    m_remainingBeats(beatsToProcess) {
    
}

void AdvanceUsingBeatsStrategy::recordSamplesProcessed(double samples, double sampleRate, PlaybackInfo & curPlaybackInfo) {
    m_remainingBeats -= mse::samplesToBeats(samples, sampleRate, curPlaybackInfo);
    m_remainingBeats = std::max(0.0, m_remainingBeats);
}

void AdvanceUsingBeatsStrategy::endCurrentBeat(PlaybackInfo &) {
    m_remainingBeats = std::floor(m_remainingBeats);
}

double AdvanceUsingBeatsStrategy::getRemainingSamples(double sampleRate, PlaybackInfo & curPlaybackInfo) {
    return mse::beatsToSamples(m_remainingBeats, sampleRate, curPlaybackInfo);
}


AdvanceUsingSamplesStrategy::AdvanceUsingSamplesStrategy(double samplesToProcess) :
    m_remainingSamples(samplesToProcess) {
    
}

void AdvanceUsingSamplesStrategy::recordSamplesProcessed(double samples, double sampleRate, PlaybackInfo & curPlaybackInfo) {
    m_remainingSamples -= samples;
    m_remainingSamples = std::max(0.0, m_remainingSamples);
}

double AdvanceUsingSamplesStrategy::getRemainingSamples(double sampleRate, PlaybackInfo & curPlaybackInfo) {
    return m_remainingSamples;
}

void AdvanceUsingSamplesStrategy::endCurrentBeat(PlaybackInfo &) {
    //nothing to do
}


AdvanceUsingQuarterNoteStrategy::AdvanceUsingQuarterNoteStrategy(double quarterNotesToProcess) :
m_remainingQuarterNotes(quarterNotesToProcess) {
    
}

void AdvanceUsingQuarterNoteStrategy::recordSamplesProcessed(double samples, double sampleRate, PlaybackInfo & curPlaybackInfo) {
    m_remainingQuarterNotes -= samplesToQuarterNotes(samples, sampleRate, curPlaybackInfo);
    m_remainingQuarterNotes = std::max(0.0, m_remainingQuarterNotes);
}

double AdvanceUsingQuarterNoteStrategy::getRemainingSamples(double sampleRate, PlaybackInfo & curPlaybackInfo)  {
    return quarterNotesToSamples(m_remainingQuarterNotes, sampleRate, curPlaybackInfo);
}

void AdvanceUsingQuarterNoteStrategy::endCurrentBeat(PlaybackInfo & curPlaybackInfo) {
    double remainingBeats = mse::quarterNotesToBeats(m_remainingQuarterNotes, curPlaybackInfo);
    remainingBeats = std::floor(remainingBeats);
    m_remainingQuarterNotes = mse::beatsToQuarterNotes(remainingBeats, curPlaybackInfo);
}

inline double AdvanceUsingQuarterNoteStrategy::quarterNotesToSamples(double qNotes, double sampleRate, PlaybackInfo &playbackInfo) const {
    double beats = mse::quarterNotesToBeats(qNotes, playbackInfo);
    return mse::beatsToSamples(beats, sampleRate, playbackInfo);
}

inline double AdvanceUsingQuarterNoteStrategy::samplesToQuarterNotes(double samples, double sampleRate, PlaybackInfo &playbackInfo) const {
    double beats = mse::samplesToBeats(samples, sampleRate, playbackInfo);
    return mse::beatsToQuarterNotes(beats, playbackInfo);
}
