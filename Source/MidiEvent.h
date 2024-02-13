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
    NoteInfo();
    NoteInfo(int notNumber, uint8 velo, int lengthInSamples);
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
    MidiEvent(uint64_t ts, int duration, int midiChannel, int midiNoteNumber, uint8 velo);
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

using MidiEventPtr = std::shared_ptr<const MidiEvent>;
using MidiEventMap =  std::multimap<double, MidiEventPtr, std::less<double>>;
using EventIterator = MidiEventMap::iterator;


#endif /* MidiEvent_hpp */
