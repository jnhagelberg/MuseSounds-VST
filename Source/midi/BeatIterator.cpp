//
//  BeatIterator.cpp
//  UnitTestRunner
//
//  Created by Jeff Hagelberg on 2/4/24.
//

#include "BeatIterator.h"
#include "AbstractEventQueue.h"
#include "../utils/Utilities.h"

BeatIterator::BeatIterator(const PlaybackInfo &startPlaybackInfo,
                           MidiEventIterator eventIt,
                           const MidiEventIterator end,
                           double sampleRate) :
m_sampleRate(sampleRate),
m_currentSampleNumber(0),
m_currentMeasureNumber(1),
m_elapsedBeatsInMeasure(0),
m_curPlaybackInfo(startPlaybackInfo),
m_nonNoteEventQueue(eventIt, end)
{
    
    MuseSoundsEvent timeZeroEvent = findEffectiveLastEventAtTimestamp(0); //find last event at "0"
    if(timeZeroEvent.newTimeSignature.has_value()) {
        m_curPlaybackInfo.beatsPerMeasure = timeZeroEvent.newTimeSignature->beatsPerMeasure;
        m_curPlaybackInfo.subdivisionQuantifier = timeZeroEvent.newTimeSignature->subdivisionQuantifier;
    }
    if(timeZeroEvent.newTempo.has_value()) {
        m_curPlaybackInfo.tempo = *timeZeroEvent.newTempo;
    }
}

void BeatIterator::advanceUsingBeats(double nBeats) {
    AdvanceUsingBeatsStrategy strategy(nBeats);
    advance(strategy);
}

void BeatIterator::advanceUsingSamples(double samples) {
    AdvanceUsingSamplesStrategy strategy(samples);
    advance(strategy);
}

void BeatIterator::advanceUsingQuarterNotes(double quarterNotes) {
    AdvanceUsingQuarterNoteStrategy strategy(quarterNotes);
    advance(strategy);
}

void BeatIterator::advance(BeatIteratorAdvanceStrategy & strategy) {
    
    while(true) {
        //# of samples we would advance in the absense of any tempo events
        double samplesToAdvance = strategy.getRemainingSamples(m_sampleRate, m_curPlaybackInfo);
        
        double endSampleNumber = m_currentSampleNumber + samplesToAdvance;
        
        //if there is a time signature event anywhere in this beat, stop
        //the beat at that event.
        unsigned long long endSampleNumberInt = static_cast<unsigned long long>(endSampleNumber);
        MidiEventPtr nextEventPtr = m_nonNoteEventQueue.removeIfTimestampLessThanOrEqualTo(endSampleNumberInt);
        
        if (nextEventPtr != nullptr) {
            unsigned long long timestamp = nextEventPtr->positionInSamples;
            std::optional<TimeSignatureInfo> newTimeSignature = nextEventPtr->newTimeSignature;
            std::optional<float> newTempo = nextEventPtr->newTempo;
            
            //if there are multiple events at this timestamp, only use the last one
            MuseSoundsEvent lastEventAtSameTimestamp = findEffectiveLastEventAtTimestamp(timestamp);
            
            if(lastEventAtSameTimestamp.newTimeSignature.has_value()) {
                newTimeSignature = lastEventAtSameTimestamp.newTimeSignature;
            }
            
            if(lastEventAtSameTimestamp.newTempo.has_value()) {
                newTempo = lastEventAtSameTimestamp.newTempo;
            }
            
        
            //If there is a time signature event, apply it first.  The time signature event
            //proessing needs to know the current sample number prior to the event
            //being processed in order to work correctly.  The tempo processing
            //logic increments the current sample number.
            
            //truncate beat (and measure) at the time signature event
            if (newTimeSignature.has_value()) {

                //process measures before event

                double samplesUntilEvent = timestamp - m_currentSampleNumber;
                double beatsUntilEvent = samplesToBeats(samplesUntilEvent);
                double wholeBeatsUntilEvent = std::floor(beatsUntilEvent);
                strategy.recordSamplesProcessed(samplesUntilEvent, m_sampleRate, m_curPlaybackInfo);
                advanceBeats(beatsUntilEvent);

                //process the event itself
                m_curPlaybackInfo.beatsPerMeasure = newTimeSignature->beatsPerMeasure;
                m_curPlaybackInfo.subdivisionQuantifier = newTimeSignature->subdivisionQuantifier;
                m_currentSampleNumber = timestamp;

                
                if (m_elapsedBeatsInMeasure > 0) {
                    //The time signature event occurs in the middle of a measure.
                    //Advance to the beginning of the next measure.

                    if (beatsUntilEvent > wholeBeatsUntilEvent) {
                        //beat was truncated
                        strategy.endCurrentBeat(m_curPlaybackInfo);
                    }
           
                    m_currentMeasureNumber++;
                    m_elapsedBeatsInMeasure = 0;
                }
            }
            
            //If there is a tempo change at the same time, process it.
            if (newTempo.has_value()) {
                double elapsedSamples = timestamp - m_currentSampleNumber;
                double elapsedBeats = samplesToBeats(elapsedSamples);
                advanceBeats(elapsedBeats);
                strategy.recordSamplesProcessed(elapsedSamples, m_sampleRate, m_curPlaybackInfo);
                m_currentSampleNumber = timestamp;
                m_curPlaybackInfo.tempo = *newTempo;
            }
        }
        else {
            //no more events
            double elapsedSamples = endSampleNumber - m_currentSampleNumber;
            double elapsedBeats = samplesToBeats(elapsedSamples);
            advanceBeats(elapsedBeats);
            strategy.recordSamplesProcessed(elapsedSamples, m_sampleRate, m_curPlaybackInfo);
            m_currentSampleNumber = endSampleNumber;
            break;
        }
    } 
}

inline void BeatIterator::advanceBeats(double nBeats) {
    m_elapsedBeatsInMeasure += nBeats;
    while (m_elapsedBeatsInMeasure >= m_curPlaybackInfo.beatsPerMeasure) {
        m_currentMeasureNumber++;
        m_elapsedBeatsInMeasure -= m_curPlaybackInfo.beatsPerMeasure;
    }
}
inline double BeatIterator::samplesToBeats(double samples) const {
    return mse::samplesToBeats(samples, m_sampleRate, m_curPlaybackInfo);
}

inline double BeatIterator::beatsToSamples(double nBeats) const {
    return mse::beatsToSamples(nBeats, m_sampleRate, m_curPlaybackInfo);
}


MuseSoundsEvent BeatIterator::findEffectiveLastEventAtTimestamp(unsigned long long sampleNumber)  {
    MuseSoundsEvent result;
    result.positionInSamples = sampleNumber;
    while(true) {
       MidiEventPtr eventPtr = m_nonNoteEventQueue.removeIfTimestampEqualTo(sampleNumber);
        if (eventPtr != nullptr) {
            
            if (eventPtr->newTimeSignature.has_value()) {
                result.newTimeSignature = eventPtr->newTimeSignature;
            }
            if  (eventPtr->newTempo.has_value()) {
                result.newTempo = eventPtr->newTempo;
            }
        }
        else {
            break;
        }
    }
    return result;
}



int BeatIterator::getMeasureNumber() {
    return static_cast<int>(std::floor(m_currentMeasureNumber));
}

double BeatIterator::getPreciseMeasureNumber() {
    return m_currentMeasureNumber + m_elapsedBeatsInMeasure / m_curPlaybackInfo.beatsPerMeasure;
}

double BeatIterator::getElapsedBeatsInMeasure() {
    return m_elapsedBeatsInMeasure;
}

double BeatIterator::getElapsedQuarterNotesInMeasure() {
    return mse::beatsToQuarterNotes(m_elapsedBeatsInMeasure, m_curPlaybackInfo);
}

unsigned long long BeatIterator::getSampleNumber() {
    return static_cast<unsigned long long>(m_currentSampleNumber);
}

const PlaybackInfo & BeatIterator::getCurrentPlaybackInfo() {
    return m_curPlaybackInfo;
}
