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

struct ReferenceCountedEvent {
    int noteOnCount;
    std::shared_ptr<MuseSoundsEvent> event;
};

class MuseSoundsEventGenerator {
public:
//note number -> event map
typedef HashMap<int, ReferenceCountedEvent> map_type;
typedef std::shared_ptr<map_type> map_ptr_type;

MuseSoundsEventGenerator(std::shared_ptr<MuseSoundsEventBuffer> bufferToUpdate);
void processMidiMessage(uint64_t currentTimeInSamples, const MidiMessageMetadata& m);

/**
 *  Add any unresolved events to the buffer
 */
void finalize(uint64_t finalEventTime);
int getTotalIncompleteEvents() const;
private:
    static constexpr int N_MIDI_CHANNELS = 16;
    static const map_ptr_type NULL_MAP_POINTER;
    map_ptr_type incompleteEvents[N_MIDI_CHANNELS]; //note number to events by channel
    const std::shared_ptr<MuseSoundsEventBuffer> bufferToUpdate;
    //off time is in number of samples
    void completeEvent(map_ptr_type mapForChannel, std::shared_ptr<MuseSoundsEvent> event, uint64_t offTime);
    std::shared_ptr<MuseSoundsEvent> makeEvent(uint64_t currentTimeInSamples, const MidiMessageMetadata &md) const;
    void updateEventLength(std::shared_ptr<MuseSoundsEvent> event, uint64_t offTime) const;
};

#endif /* MuseSoundsEventGenerator_h */
