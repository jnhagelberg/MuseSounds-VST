//
//  MidiEvent.hpp
//  MUSE_SOUNDS_EXPLORER
//
//  Created by Jeff Hagelberg on 2/1/24.
//

#ifndef MidiEvent_h
#define MidiEvent_h

#include <stdio.h>
#include <optional>
#include <JuceHeader.h>
#include <vector>

struct NoteInfo {
    int noteNumber;
    uint8 velocity;
    int lengthInSamples;
};


struct MidiEvent {
    MidiEvent();
    MidiEvent(uint64_t positionInSamples);
    MidiEvent(uint64_t positionInSamples, NoteInfo& noteInfo);
    MidiEvent(uint64_t positionInSamples, float newTempo);
    MidiEvent(uint64_t positionInSamples, int newBeatsPerMeasure);
    uint64_t positionInSamples;
    std::optional<NoteInfo> noteInfo;
    std::optional<float> newTempo;
    std::optional<int> newBeatsPerMeasure;
    int channel;
    bool operator==(const MidiEvent& other) const;
    bool operator<(const MidiEvent& other) const;
    bool operator>(const MidiEvent& other) const;
};

juce::String&  operator<< (juce::String& string, MidiEvent &value);

using MidiEventMap =  std::multimap<double,std::shared_ptr<const MidiEvent>, std::less<double>>;
using EventIterator = MidiEventMap::iterator;


#endif /* MidiEvent_hpp */
