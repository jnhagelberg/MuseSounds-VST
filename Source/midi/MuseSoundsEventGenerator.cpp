//
//  MuseSoundsEventGenerator.cpp
//  MuseSoundsExplorer
//
//  Created by Jeff Hagelberg on 1/4/24.
//  Copyright © 2024 JUCE. All rights reserved.
//

#include <stdio.h>

#include "MuseSoundsEventGenerator.h"

const MuseSoundsEventGenerator::map_ptr_type MuseSoundsEventGenerator::NULL_MAP_POINTER = std::shared_ptr<map_type>(nullptr);

MuseSoundsEventGenerator::MuseSoundsEventGenerator(std::shared_ptr<MuseSoundsEventBuffer> theBufferToUpdate)  : bufferToUpdate(theBufferToUpdate) {

    for(int channel = 0; channel < N_MIDI_CHANNELS; channel++) {
        incompleteEvents[channel] = NULL_MAP_POINTER;
    }
}

int MuseSoundsEventGenerator::getTotalIncompleteEvents() const {
    int total = 0;
    for(int channel = 0; channel < N_MIDI_CHANNELS; channel++) {
        map_ptr_type mapForChannel = incompleteEvents[channel];
        if (mapForChannel != NULL_MAP_POINTER) {
            total += mapForChannel->size();
        }
    }
    return total;
}


/**
* Events must be added in sequential order by timestamp
*/
void MuseSoundsEventGenerator::processMidiMessage(uint64_t currentTimeInSamples, const MidiMessageMetadata& md) {
   
    MidiMessage message = md.getMessage();
    if (message.isAllNotesOff()) {
        finalize(currentTimeInSamples + md.samplePosition);
        return;
    }
    if (! message.isNoteOnOrOff()) {
        return;
    }
    int channel = message.getChannel();
    int midiNoteNumber = message.getNoteNumber();
    uint8 velo = message.getVelocity();
    map_ptr_type mapForChannel = incompleteEvents[channel];
    
    //initialize map for this channel if needed
    if (mapForChannel == NULL_MAP_POINTER) {
        incompleteEvents[channel] = std::make_shared<map_type>();
        mapForChannel = incompleteEvents[channel];
    }
    
    //The sample number in the MidiMessageMetadata is relative to the current time
    //in samples.  We need to convert it to an absolute time.
    uint64_t overallTime = currentTimeInSamples + md.samplePosition;
    if (message.isNoteOn() && velo > 0) { //treat velo=0 as note off
         if (!mapForChannel->contains(midiNoteNumber)) {
            std::shared_ptr<MuseSoundsEvent> newEvent = makeEvent(currentTimeInSamples, md);
             ReferenceCountedEvent events;
             events.event = newEvent;
             events.noteOnCount=1;
             mapForChannel->set(midiNoteNumber, events);
        }
        else {
            //note was already on.  Add additioanl event
            ReferenceCountedEvent & event = mapForChannel->getReference(midiNoteNumber);
            if(overallTime < event.event->positionInSamples) {
                event.event->positionInSamples = overallTime;
                event.event->noteInfo->velocity = velo;
            }
            event.noteOnCount++;
        }
    }
    else {
        if (mapForChannel->contains(midiNoteNumber)) {
            //note was turned on.  Add event to buffer to turn it off
            ReferenceCountedEvent & event = mapForChannel->getReference(midiNoteNumber);
            if (event.noteOnCount == 1) {
                completeEvent(mapForChannel, event.event, overallTime);
            }
            else {
                event.noteOnCount--;
                //ensure length covers whole range of on/off events.
                updateEventLength(event.event, overallTime);
            }
        }
        else {
            //note was not on.  Nothing to do.
        }
    }
}


std::shared_ptr<MuseSoundsEvent> MuseSoundsEventGenerator::makeEvent(uint64_t currentTimeInSamples, const MidiMessageMetadata &md) const {
    MidiMessage message = md.getMessage();
    uint64_t overallTime = currentTimeInSamples + md.samplePosition;
    std::shared_ptr<MuseSoundsEvent> newEvent = std::make_shared<MuseSoundsEvent>();
    newEvent->noteInfo = NoteInfo();
    newEvent->noteInfo->velocity = message.getVelocity();
    newEvent->channel = message.getChannel();
    newEvent->positionInSamples = overallTime;
    newEvent->noteInfo->noteNumber = message.getNoteNumber();
    newEvent->noteInfo->lengthInSamples = 0;
    return newEvent;
}


void MuseSoundsEventGenerator::updateEventLength(std::shared_ptr<MuseSoundsEvent> event, uint64_t offTime) const {
    int duration = offTime - event->positionInSamples;
    if (duration > event->noteInfo->lengthInSamples) {
        event->noteInfo->lengthInSamples = duration;
    }
}

void MuseSoundsEventGenerator::completeEvent(map_ptr_type mapForChannel, std::shared_ptr<MuseSoundsEvent> event, uint64_t offTime) {
    updateEventLength(event, offTime);
    this->bufferToUpdate->addEvent(event);
    mapForChannel->remove(event->noteInfo->noteNumber);
}

/**
*  Add any unresolved events to the buffer
*/
void MuseSoundsEventGenerator::finalize(uint64_t finalEventTime) {
    for(int channel = 0; channel < N_MIDI_CHANNELS; channel++) {
        map_ptr_type mapForChannel = incompleteEvents[channel];
        if (mapForChannel != NULL_MAP_POINTER) {
            map_type::Iterator it (*mapForChannel);
            while(it.next()) {
                std::shared_ptr<MuseSoundsEvent> event = it.getValue().event;
                completeEvent(mapForChannel, event, finalEventTime);
            }
        }
    }
}
