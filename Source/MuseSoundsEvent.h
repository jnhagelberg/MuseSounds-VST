//
//  MuseSoundsEvent.h
//
//  MUSE_SOUNDS_EXPLORER
//
//  Created by Jeff Hagelberg on 2/1/24.
//

#ifndef MuseSoundsEvent_h
#define MuseSoundsEvent_h

#include <stdio.h>
#include <optional>
#include <JuceHeader.h>

struct NoteInfo {
    NoteInfo();
    NoteInfo(int notNumber, uint8 velo, int lengthInSamples);
    int noteNumber;
    uint8 velocity;
    int lengthInSamples;
};

struct MuseSoundsEvent {
    MuseSoundsEvent();
    MuseSoundsEvent(uint64_t positionInSamples);
    MuseSoundsEvent(uint64_t positionInSamples, NoteInfo& noteInfo);
    MuseSoundsEvent(uint64_t positionInSamples, float newTempo);
    MuseSoundsEvent(uint64_t positionInSamples, int newBeatsPerMeasure);
    MuseSoundsEvent(uint64_t ts, int duration, int midiChannel, int midiNoteNumber, uint8 velo);
    uint64_t positionInSamples;
    std::optional<NoteInfo> noteInfo;
    std::optional<float> newTempo;
    std::optional<int> newBeatsPerMeasure;
    int channel;
    bool operator==(const MuseSoundsEvent& other) const;
    bool operator<(const MuseSoundsEvent& other) const;
    bool operator>(const MuseSoundsEvent& other) const;
};

juce::String&  operator<< (juce::String& string, MuseSoundsEvent &value);

using MidiEventPtr = std::shared_ptr<const MuseSoundsEvent>;
using MidiEventMap = std::multimap<uint64_t, MidiEventPtr, std::less<uint64_t>>;
using MidiEventIterator = MidiEventMap::iterator;


#endif /* MuseSoundsEvent_h */
