//
//  BeatIterator.cpp
//  UnitTestRunner
//
//  Created by Jeff Hagelberg on 2/4/24.
//

#include "BeatIterator.h"
#include "AbstractEventQueue.h"


BeatBasedPositionTracker::BeatBasedPositionTracker(double beatsToProcess) :
    m_totalBeats(beatsToProcess),
    m_remainingBeats(beatsToProcess) {
    
}
double BeatIterator::samplesToBeats(double nSamples) {
    return nSamples * m_curPlaybackInfo.tempo / (60.0 * m_sampleRate);
    
}
double BeatIterator::beatsToSamples(double nBeats) {
    return nBeats * 60.0 * m_sampleRate / m_curPlaybackInfo.tempo;
}


void BeatIterator::setCurrentPosition(unsigned long long nSamples) {
    //reset everything to the beginning
    
    //advance to current position
    unsigned long long remainingSamples = nSamples;
}


inline double PositionTracker::samplesToBeats(double nSamples, double sampleRate, PlaybackInfo & playbackInfo) const {
    return nSamples * playbackInfo.tempo / (60.0 * sampleRate);
}

inline double PositionTracker::beatsToSamples(double nBeats, double sampleRate, PlaybackInfo & playbackInfo) const {
    return nBeats * 60.0 * sampleRate / playbackInfo.tempo;
}

void BeatBasedPositionTracker::consumeSamples(double samples, double sampleRate, PlaybackInfo & curPlaybackInfo) {
    m_remainingBeats -= samplesToBeats(samples, sampleRate, curPlaybackInfo);
}

double BeatBasedPositionTracker::getRemainingSamples(double sampleRate, PlaybackInfo & curPlaybackInfo) {
    return beatsToSamples(m_remainingBeats, sampleRate, curPlaybackInfo);
}

double BeatBasedPositionTracker::getBeatsProcessed() {
    return m_totalBeats;
}


void BeatIterator::advance(PositionTracker & tracker) {
    
    while(true) {
        //# of samples we would advance in the absense of any tempo events
        double samplesToAdvance = tracker.getRemainingSamples(m_sampleRate, m_curPlaybackInfo);
        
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
                tracker.consumeSamples(elapsedSamples, m_sampleRate, m_curPlaybackInfo);
                m_currentSampleNumber = timestamp;
                m_curPlaybackInfo.tempo = *newTempo;
            }
            
            //truncate beat (and measure) at the time signature event
            if (newBeatsPerMeasure.has_value()) {
                m_currentSampleNumber = timestamp;
                m_currentMeasureNumber++;
                m_elapsedBeatsInMeasure = 0;
                m_curPlaybackInfo.beatsPerMeasure = *newBeatsPerMeasure;
                return;
            }
        }
        else {
            //no more events
            m_currentSampleNumber = endSampleNumber;
            break;
        }
    }
    
    m_elapsedBeatsInMeasure += tracker.getBeatsProcessed();
    while (m_elapsedBeatsInMeasure >= m_curPlaybackInfo.beatsPerMeasure) {
        m_currentMeasureNumber++;
        m_elapsedBeatsInMeasure -= m_curPlaybackInfo.beatsPerMeasure;
    }
 
}

void BeatIterator::advance(double nBeats) {
    BeatBasedPositionTracker tracker(nBeats);
    advance(tracker);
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
