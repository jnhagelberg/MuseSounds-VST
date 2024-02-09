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
    double samplesToAdvance = nBeats * 60.0 * m_sampleRate / m_curPlaybackInfo.tempo;

    
    double endSampleNumber = m_currentSampleNumber + samplesToAdvance;
    
    //if there is a time signature event anywhere in this beat, stop
    //the beat at that event.
    std::optional<MidiEvent> nextEvent = m_timeSignatureEventQueue.removeIfTimestampLessThanOrEqualTo(endSampleNumber);
    
    if (nextEvent.has_value()) {
        unsigned long long timestamp = (*nextEvent).positionInSamples;
        //if there are multiple time signature events at this timestamp, only use the last one
        std::optional<MidiEvent> lastEventAtSameTimestamp = findLastTimeSignatureEventWithTimestampLessThanOrEqualTo(timestamp);
        if(lastEventAtSameTimestamp.has_value()) {
            nextEvent = lastEventAtSameTimestamp;
        }
        //truncate beat at the time signature event
        MidiEvent event = *nextEvent;
        m_currentSampleNumber = event.positionInSamples;
        m_currentMeasureNumber++;
        m_elapsedBeatsInMeasure = 0;
        m_curPlaybackInfo.beatsPerMeasure = *event.newBeatsPerMeasure;
        return;
    }

    
    
    m_elapsedBeatsInMeasure += nBeats;
    if (m_elapsedBeatsInMeasure >= m_curPlaybackInfo.beatsPerMeasure) {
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

std::optional<MidiEvent> BeatIterator::findLastTimeSignatureEventWithTimestampLessThanOrEqualTo(unsigned long long sampleNumber)  {
    std::optional<MidiEvent> last;
    while(true) {
        std::optional<MidiEvent> event = m_timeSignatureEventQueue.removeIfTimestampLessThanOrEqualTo(sampleNumber);
        if (event.has_value()) {
            last = event;
        }
        else {
            break;
        }
    }
    return last;
}

void BeatIterator::advanceToNextTempoEvent(EventIterator &it) {
    it++;
}

BeatIterator::BeatIterator(PlaybackInfo startPlaybackInfo,
                           EventIterator eventIt,
                           const EventIterator end,
                           double sampleRate) :
m_it(eventIt),
m_curPlaybackInfo(startPlaybackInfo),
m_currentSampleNumber(0),
m_currentMeasureNumber(1),
m_elapsedBeatsInMeasure(0),
m_timeSignatureEventQueue(eventIt, end),
m_sampleRate(sampleRate){
    
    std::optional<MidiEvent> timeZeroInfo = findLastTimeSignatureEventWithTimestampLessThanOrEqualTo(0); //find last event at "0"
    if(timeZeroInfo.has_value()) {
        MidiEvent timeZeroEvent = *timeZeroInfo;
        m_curPlaybackInfo.beatsPerMeasure = *timeZeroEvent.newBeatsPerMeasure;
    }
}

int BeatIterator::getMeasureNumber() {
    return std::floor(m_currentMeasureNumber);
}

double BeatIterator::getPreciseMeasureNumber() {
    return m_currentMeasureNumber + m_elapsedBeatsInMeasure / m_curPlaybackInfo.beatsPerMeasure;
}
unsigned long long BeatIterator::getSampleNumber() {
    return static_cast<unsigned long long>(m_currentSampleNumber);
}

const PlaybackInfo & BeatIterator::getCurrentPlaybackInfo() {
    return m_curPlaybackInfo;
}
