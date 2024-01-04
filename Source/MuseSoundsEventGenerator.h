//
//  MuseSoundsEventGenerator.h
//  MuseSoundsExplorer
//
//  Created by Jeff Hagelberg on 1/3/24.
//  Copyright © 2024 JUCE. All rights reserved.
//

#ifndef MuseSoundsEventGenerator_h
#define MuseSoundsEventGenerator_h

#include <JuceHeader.h>
#include "MuseSoundsEvent.h"
#include "MuseSoundsEventBuffer.h"

class MuseSoundsEventGenerator {
public:
typedef HashMap<int, std::shared_ptr<MuseSoundsEvent>> map_type;
typedef std::shared_ptr<map_type> map_ptr_type;

MuseSoundsEventGenerator(std::shared_ptr<MuseSoundsEventBuffer> bufferToUpdate);
void processMidiMessage(const MidiMessage& m);
bool canProcessEvent(const MidiMessage &event) const;
    
/**
 *  Add any unresolved events to the buffer
 */
void finalize(double finalEventTime);
int getTotalIncompleteEvents() const;
private:
    static constexpr int N_MIDI_CHANNELS = 16;
    static const map_ptr_type NULL_MAP_POINTER;
    map_ptr_type incompleteEvents[N_MIDI_CHANNELS]; //note number to events by channel
    const std::shared_ptr<MuseSoundsEventBuffer> bufferToUpdate;
    void completeEvent(map_ptr_type mapForChannel, std::shared_ptr<MuseSoundsEvent> event, double offTime);
};

#endif /* MuseSoundsEventGenerator_h */
