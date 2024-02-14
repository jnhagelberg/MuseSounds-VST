//
//  BeatIterator.cpp
//  UnitTestRunner
//
//  Created by Jeff Hagelberg on 2/4/24.
//

#include "BeatIterator.h"
#include "AbstractEventQueue.h"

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
    if(timeZeroEvent.newBeatsPerMeasure.has_value()) {
        m_curPlaybackInfo.beatsPerMeasure = *timeZeroEvent.newBeatsPerMeasure;
    }
    if(timeZeroEvent.newTempo.has_value()) {
        m_curPlaybackInfo.tempo = *timeZeroEvent.newTempo;
    }
}

void BeatIterator::advanceUsingBeats(double nBeats) {
    AdvanceUsingBeatsStrategy strategy(nBeats);
    advance(strategy);
}

void BeatIterator::advanceUsingSamples(unsigned long long samples) {
    AdvanceUsingSamplesStrategy strategy(samples);
    advance(strategy);
}


void BeatIterator::advance(BeatIteratorAdvanceStrategy & strategy) {
    
    while(true) {
        //# of samples we would advance in the absense of any tempo events
        double samplesToAdvance = strategy.getRemainingSamples(m_sampleRate, m_curPlaybackInfo);
        
        double endSampleNumber = m_currentSampleNumber + samplesToAdvance;
        
        //if there is a time signature event anywhere in this beat, stop
        //the beat at that event.
        MidiEventPtr nextEventPtr = m_nonNoteEventQueue.removeIfTimestampLessThanOrEqualTo(endSampleNumber);
        
        if (nextEventPtr != nullptr) {
            unsigned long long timestamp = nextEventPtr->positionInSamples;
            std::optional<int> newBeatsPerMeasure = nextEventPtr->newBeatsPerMeasure;
            std::optional<float> newTempo = nextEventPtr->newTempo;
            
            //if there are multiple events at this timestamp, only use the last one
            MuseSoundsEvent lastEventAtSameTimestamp = findEffectiveLastEventAtTimestamp(timestamp);
            
            if(lastEventAtSameTimestamp.newBeatsPerMeasure.has_value()) {
                newBeatsPerMeasure = lastEventAtSameTimestamp.newBeatsPerMeasure;
            }
            
            if(lastEventAtSameTimestamp.newTempo.has_value()) {
                newTempo = lastEventAtSameTimestamp.newTempo;
            }
            
            //if there is a new tempo, apply it first.  It needs to be applied
            //in the event there is both a time signature and a tempo event at the
            //same sample position
            if (newTempo.has_value()) {
                double elapsedSamples = timestamp - m_currentSampleNumber;
                double elapsedBeats = samplesToBeats(elapsedSamples);
                advanceBeats(elapsedBeats);
                strategy.recordSamplesProcessed(elapsedSamples, m_sampleRate, m_curPlaybackInfo);
                m_currentSampleNumber = timestamp;
                m_curPlaybackInfo.tempo = *newTempo;
            }
            
            //truncate beat (and measure) at the time signature event
            if (newBeatsPerMeasure.has_value()) {
                double elapsedSamples = timestamp - m_currentSampleNumber;
                double elapsedBeats = samplesToBeats(elapsedSamples-1);
                strategy.recordSamplesProcessed(elapsedSamples, m_sampleRate, m_curPlaybackInfo);
                strategy.endCurrentBeat();
                //process beat advancement prior to the time signature
                //change to ensure that we are in the right measure prior
                //to advancing the measure number.
                advanceBeats(elapsedBeats);
                m_currentSampleNumber = timestamp;
                m_currentMeasureNumber++;
                m_elapsedBeatsInMeasure = 0;
                m_curPlaybackInfo.beatsPerMeasure = *newBeatsPerMeasure;
          
                //return;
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
    
//    m_elapsedBeatsInMeasure += strategy.getBeatsProcessed();
//    while (m_elapsedBeatsInMeasure >= m_curPlaybackInfo.beatsPerMeasure) {
//        m_currentMeasureNumber++;
//        m_elapsedBeatsInMeasure -= m_curPlaybackInfo.beatsPerMeasure;
//    }
 
}

inline void BeatIterator::advanceBeats(double nBeats) {
    m_elapsedBeatsInMeasure += nBeats;
    while (m_elapsedBeatsInMeasure >= m_curPlaybackInfo.beatsPerMeasure) {
        m_currentMeasureNumber++;
        m_elapsedBeatsInMeasure -= m_curPlaybackInfo.beatsPerMeasure;
    }
}
inline double BeatIterator::samplesToBeats(double samples) {
    return samples * m_curPlaybackInfo.tempo / (60.0 * m_sampleRate);
}


MuseSoundsEvent BeatIterator::findEffectiveLastEventAtTimestamp(unsigned long long sampleNumber)  {
    MuseSoundsEvent result;
    result.positionInSamples = sampleNumber;
    while(true) {
       MidiEventPtr eventPtr = m_nonNoteEventQueue.removeIfTimestampEqualTo(sampleNumber);
        if (eventPtr != nullptr) {
            
            if (eventPtr->newBeatsPerMeasure.has_value()) {
                result.newBeatsPerMeasure = eventPtr->newBeatsPerMeasure;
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
    return std::floor(m_currentMeasureNumber);
}

double BeatIterator::getPreciseMeasureNumber() {
    return m_currentMeasureNumber + m_elapsedBeatsInMeasure / m_curPlaybackInfo.beatsPerMeasure;
}

double BeatIterator::getElapsedBeatsInMeasure() {
    return m_elapsedBeatsInMeasure;
}

unsigned long long BeatIterator::getSampleNumber() {
    return static_cast<unsigned long long>(m_currentSampleNumber);
}

const PlaybackInfo & BeatIterator::getCurrentPlaybackInfo() {
    return m_curPlaybackInfo;
}
