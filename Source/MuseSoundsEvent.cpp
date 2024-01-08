//
//  MuseSoundsEvent.cpp
//  MUSE_SOUNDS_EXPLORER
//
//  Created by Jeff Hagelberg on 1/5/24.
//

#include <stdio.h>

#include "MuseSoundsEvent.h"
juce::String& operator<<(juce::String &strm, const MuseSoundsEvent &event) {
    return strm << "MuseSoundsEvent[noteNumber=" << event.noteNumber <<
    ", velocity=" << event.velocity <<
    ", channel=" << event.channel <<
    ", midiTimestamp=" << event.timestampInSamples <<
    ", midiDuration=" << event.durationInSamples << "]";
}
