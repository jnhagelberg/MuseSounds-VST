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
    NoteInfo(int noteNumber, uint8 velo, unsigned long long lengthInSamples);
    int noteNumber;
    uint8 velocity;
    unsigned long long lengthInSamples;
    bool operator==(const NoteInfo& other) const;
};

struct TimeSignatureInfo {
    TimeSignatureInfo();
    TimeSignatureInfo(int beatsPerMeasure, int subdivisionQuantifier);
    int beatsPerMeasure; //numerator
    int subdivisionQuantifier; //denominator
    bool operator==(const TimeSignatureInfo& other) const;
};

struct MuseSoundsEvent {
    MuseSoundsEvent();
    MuseSoundsEvent(uint64_t positionInSamples);
    MuseSoundsEvent(uint64_t positionInSamples, NoteInfo& noteInfo);
    MuseSoundsEvent(uint64_t positionInSamples, float newTempo);
    MuseSoundsEvent(uint64_t positionInSamples, int newBeatsPerMeasure);
    MuseSoundsEvent(uint64_t ts, int duration, int midiChannel, int midiNoteNumber, uint8 velo);
    unsigned long long positionInSamples;
    std::optional<NoteInfo> noteInfo;
    std::optional<float> newTempo;
    std::optional<TimeSignatureInfo> newTimeSignature;
    int channel;
    bool operator==(const MuseSoundsEvent& other) const;
    bool operator<(const MuseSoundsEvent& other) const;
    bool operator>(const MuseSoundsEvent& other) const;
private:
   
};

juce::String&  operator<< (juce::String& string, MuseSoundsEvent &value);

using MidiEventPtr = std::shared_ptr<const MuseSoundsEvent>;
using MidiEventMap = std::multimap<double, MidiEventPtr, std::less<double>>;
using MidiEventIterator = MidiEventMap::iterator;


#endif /* MuseSoundsEvent_h */
