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

bool MuseSoundsEventGenerator::canProcessEvent(const MidiMessage &event) const {
    return event.isNoteOnOrOff();
}

/**
* Events must be added in sequential order by timestamp
*/
void MuseSoundsEventGenerator::processMidiMessage(const MidiMessage& m) {
    jassert(canProcessEvent(m));
    int channel = m.getChannel();
    int midiNoteNumber = m.getNoteNumber();
    map_ptr_type mapForChannel = incompleteEvents[channel];
    
    //initialize map for this channel if needed
    if (mapForChannel == NULL_MAP_POINTER) {
        incompleteEvents[channel] = std::make_shared<map_type>();
        mapForChannel = incompleteEvents[channel];
    }
    
    if (m.isNoteOn()) {
        if (!mapForChannel->contains(midiNoteNumber)) {
            std::shared_ptr<MuseSoundsEvent> newEvent = std::make_shared<MuseSoundsEvent>();
            float velocity = m.getFloatVelocity();
            newEvent->velocity = velocity;
            newEvent->channel = channel;
            newEvent->midiTimestamp = m.getTimeStamp();
            newEvent->noteNumber = midiNoteNumber;
        }
        else {
            //note was already on.  Ignore the event
        }
    }
    else {
        if (mapForChannel->contains(midiNoteNumber)) {
            //note was turned on.  Add event to buffer to turn it off
            std::shared_ptr<MuseSoundsEvent> event = mapForChannel->getReference(midiNoteNumber);
            completeEvent(mapForChannel, event, m.getTimeStamp());
        }
        else {
            //note was not on.  Nothing to do.
        }
    }
}

void MuseSoundsEventGenerator::completeEvent(map_ptr_type mapForChannel, std::shared_ptr<MuseSoundsEvent> event, double offTime) {
    double duration = event->midiTimestamp - offTime;
    event->midiDuration = duration;
    this->bufferToUpdate->addEvent(event);
    mapForChannel->remove(event->noteNumber);
}

/**
*  Add any unresolved events to the buffer
*/
void MuseSoundsEventGenerator::finalize(double finalEventTime) {
    for(int channel = 0; channel < N_MIDI_CHANNELS; channel++) {
        map_ptr_type mapForChannel = incompleteEvents[channel];
        if (mapForChannel != NULL_MAP_POINTER) {
            map_type::Iterator it (*mapForChannel);
            while(it.next()) {
                std::shared_ptr<MuseSoundsEvent> event = it.getValue();
                completeEvent(mapForChannel, event, finalEventTime);
            }
        }
    }
}
