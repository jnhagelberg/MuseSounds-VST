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

    
    int endSampleNumber = m_currentSampleNumber + samplesToAdvance;
    
    //if there is a time signature event anywhere in this beat, stop
    //the beat at that event.
    std::optional<MidiEvent> lastTimeSigEvent = findLastTimeSignatureEventBefore(endSampleNumber);
    if (lastTimeSigEvent.has_value()) {
        //truncate beat at the time signature event
        MidiEvent event = *lastTimeSigEvent;
        m_currentSampleNumber = event.positionInSamples;
        m_currentMeasureNumber++;
        m_elapsedBeatsInMeasure = 0;
        return;
    }

    
    
    m_elapsedBeatsInMeasure += nBeats;
    if (m_elapsedBeatsInMeasure >  m_curPlaybackInfo.beatsPerMeasure) {
        m_currentMeasureNumber++;
        m_elapsedBeatsInMeasure = 0;
    }
    m_currentSampleNumber = endSampleNumber;


    
    
    //determine timestamp of next tempo or time signature event
    
    
    //check if there is a time signature event to apply.  If so, update
    //counters.  There is a time signature event to apply if the
    //position of the next time signature event is <= the current position
    
    //let's assume that m_samplePosition has been updated
    
    
    
    
    //check if we have moved to the start of a new meaure.  If so, reset measure counter
    
}

std::optional<MidiEvent> BeatIterator::findLastTimeSignatureEventBefore(unsigned long long sampleNumber)  {
    std::optional<MidiEvent> last;
    while((last = m_timeSignatureEventQueue.removeIfBefore(sampleNumber)).has_value()) {
        //advance
    }
    return last;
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
