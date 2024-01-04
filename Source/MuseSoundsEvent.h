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
    
    MuseSoundsEvent(double ts, double duration, int midiChannel, int midiNoteNumber, float velo) :
        noteNumber(midiNoteNumber),
        velocity(velo),
        channel(midiChannel),
        midiTimestamp(ts),
        midiDuration(duration)
    {
        
    }
    
    int noteNumber;
    float velocity;
    int channel;
    
    //==============================================================================
    /** Returns the timestamp associated with this message.

        The exact meaning of this time and its units will vary, as messages are used in
        a variety of different contexts.

        If you're getting the message from a midi file, this could be a time in seconds, or
        a number of ticks - see MidiFile::convertTimestampTicksToSeconds().

        If the message is being used in a MidiBuffer, it might indicate the number of
        audio samples from the start of the buffer.

        If the message was created by a MidiInput, see MidiInputCallback::handleIncomingMidiMessage()
        for details of the way that it initialises this value.

        @see setTimeStamp, addToTimeStamp
    */
    double midiTimestamp;
    
    //duration in the same units as the timestamp
    double midiDuration;
    
    //Overloads < for use in sorting
    bool operator<(const MuseSoundsEvent& other) const noexcept  {
        return midiTimestamp <  other.midiTimestamp;
    }
    
    bool operator>(const MuseSoundsEvent& other) const noexcept  {
        return midiTimestamp > other.midiTimestamp;
    }
  
    bool operator==(const MuseSoundsEvent& other) const noexcept {
        return
        noteNumber == other.noteNumber &&
        eq(velocity, other.velocity) &&
        channel == other.channel &&
        eq(midiTimestamp,other.midiTimestamp) &&
        eq(midiDuration, other.midiDuration);
    }
private:
    friend juce::String& operator<<(juce::String&, const MuseSoundsEvent&);
    
};


#endif /* MuseSoundsEvent_h */
