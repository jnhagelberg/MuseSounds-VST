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
    uint8_t velocity;
    int lengthInSamples;
};


struct MidiEvent {
    MidiEvent();
    MidiEvent(unsigned long long positionInSamples);
    MidiEvent(unsigned long long positionInSamples, NoteInfo& noteInfo);
    MidiEvent(unsigned long long positionInSamples, float newTempo);
    MidiEvent(unsigned long long positionInSamples, int newBeatsPerMeasure);
    unsigned long long positionInSamples;
    std::optional<NoteInfo> noteInfo;
    std::optional<float> newTempo;
    std::optional<int> newBeatsPerMeasure;
    bool operator==(const MidiEvent& other) const;
    bool operator<(const MidiEvent& left) const;
    
};

juce::String&  operator<< (juce::String& string, MidiEvent &value);

using MidiEventMap =  std::multimap<double,std::shared_ptr<const MidiEvent>, std::less<double>>;
using EventIteratorNew = MidiEventMap::iterator;
using EventVector = std::vector<std::shared_ptr<const MidiEvent>>;
using EventIterator = MidiEventMap::iterator;


#endif /* MidiEvent_hpp */
