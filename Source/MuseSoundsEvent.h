//
//  MuseSoundsEvent.h
//  MuseSoundsExplorer
//
//  Created by Jeff Hagelberg on 1/3/24.
//  Copyright © 2024 JUCE. All rights reserved.
//

#ifndef MuseSoundsEvent_h
#define MuseSoundsEvent_h

#include "Utilities.h"
/**
 * Minimum information needed to
 * generate the MuseSounds note events
 * in realtime
 *
 *Articulations and tempos are processed in real time
 */
struct MuseSoundsEvent {
    
    MuseSoundsEvent() {
        
    }
    
    MuseSoundsEvent(uint64_t ts, int duration, int midiChannel, int midiNoteNumber, uint8 velo) :
        noteNumber(midiNoteNumber),
        velocity(velo),
        channel(midiChannel),
        timestampInSamples(ts),
        durationInSamples(duration)
    {
        
    }
    
    int noteNumber;
    uint8 velocity;
    int channel;
    
    //absolute timestamp in units of audio samplers
    uint64_t timestampInSamples;
    
    //duration in terms of audio samples
    int durationInSamples;
    
    //Overloads < for use in sorting
    bool operator<(const MuseSoundsEvent& other) const noexcept  {
        return timestampInSamples <  other.timestampInSamples;
    }
    
    bool operator>(const MuseSoundsEvent& other) const noexcept  {
        return timestampInSamples > other.timestampInSamples;
    }
  
    bool operator==(const MuseSoundsEvent& other) const noexcept {
        return
        noteNumber == other.noteNumber &&
        velocity == other.velocity &&
        channel == other.channel &&
        timestampInSamples == other.timestampInSamples &&
        durationInSamples == other.durationInSamples;
    }
private:
    friend juce::String& operator<<(juce::String&, const MuseSoundsEvent&);
    
};


#endif /* MuseSoundsEvent_h */
