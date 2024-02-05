//
//  BeatIterator.cpp
//  UnitTestRunner
//
//  Created by Jeff Hagelberg on 2/4/24.
//

#include "BeatIterator.h"


void BeatIterator::advance(float nBeats) {
    
    //for now just handle tempo events.  Will add support for time signature events later
    
    
    //# of samples we would advance in the absense of any tempo events
    int samplesToAdvance = nBeats * 60.0 * m_sampleRate / m_curPlaybackInfo.tempo;
    
    m_elapsedBeatsInMeasure += nBeats;
    
    //determine timestamp of next tempo or time signature event
    
    
    //check if there is a time signature event to apply.  If so, update
    //counters.  There is a time signature event to apply if the
    //position of the next time signature event is <= the current position
    
    //let's assume that m_samplePosition has been updated
    
    
    
    
    //check if we have moved to the start of a new meaure.  If so, reset measure counter
    
    
}

void BeatIterator::advanceToNextTempoEvent(EventIterator &it) {
    it++;
}

BeatIterator::BeatIterator(PlaybackInfo startPlaybackInfo,
                           EventIterator eventIt,
                           const EventIterator end) :
m_it(eventIt),
m_curPlaybackInfo(startPlaybackInfo),
m_currentSampleNumber(0),
m_currentMeasureNumber(1),
m_elapsedBeatsInMeasure(0),
m_timeSignatureEventQueue(eventIt, end) {
    
}

int BeatIterator::getMeasureNumber() {
    return std::floor(m_currentMeasureNumber);
}

double BeatIterator::getPreciseMeasureNumber() {
    return m_currentMeasureNumber + m_elapsedBeatsInMeasure / m_curPlaybackInfo.beatsPerMeasure;
}
unsigned long long BeatIterator::getSampleNumber() {
    return m_currentSampleNumber;
}

const PlaybackInfo & BeatIterator::getCurrentPlaybackInfo() {
    return m_curPlaybackInfo;
}
