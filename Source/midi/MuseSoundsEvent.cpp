//
//  MidiEvent.cpp
//  MUSE_SOUNDS_EXPLORER
//
//  Created by Jeff Hagelberg on 2/1/24.
//

#include "MuseSoundsEvent.h"
#include "../utils/Utilities.h"

MuseSoundsEvent::MuseSoundsEvent() {
    
}

NoteInfo::NoteInfo(int note, uint8 velo, unsigned long long length) :
    noteNumber(note),
    velocity(velo),
lengthInSamples(length) {
    
}

NoteInfo::NoteInfo() {
    
}

bool NoteInfo::operator==(const NoteInfo& other) const {
    return noteNumber == other.noteNumber &&
           velocity == other.velocity &&
        lengthInSamples == other.lengthInSamples;
}

MuseSoundsEvent::MuseSoundsEvent(uint64_t ts, int duration, int midiChannel, int midiNoteNumber, uint8 velo) :
    positionInSamples(ts),
    noteInfo(NoteInfo(midiNoteNumber, velo, duration)),
    channel(midiChannel) {
    
}

MuseSoundsEvent::MuseSoundsEvent(unsigned long long positionInSamples) :
    positionInSamples(positionInSamples) {
    
}

MuseSoundsEvent::MuseSoundsEvent(unsigned long long positionInSamples, NoteInfo& noteInfo) :
    positionInSamples(positionInSamples),
    noteInfo(noteInfo) {
    
}

MuseSoundsEvent::MuseSoundsEvent(unsigned long long positionInSamples, float newTempo) :
    positionInSamples(positionInSamples),
    newTempo(newTempo) {
    
}
MuseSoundsEvent::MuseSoundsEvent(unsigned long long positionInSamples, int newBeatsPerMeasure) :
    positionInSamples(positionInSamples),
    newTimeSignature(TimeSignatureInfo(newBeatsPerMeasure, 4)) {
    
}

TimeSignatureInfo::TimeSignatureInfo() {
    
}
TimeSignatureInfo::TimeSignatureInfo(int beatsPerMeasure, int subdivisionQuantifier) :
    beatsPerMeasure(beatsPerMeasure),
    subdivisionQuantifier(subdivisionQuantifier) {
}


bool TimeSignatureInfo::operator==(const TimeSignatureInfo& other) const {
    return beatsPerMeasure == other.beatsPerMeasure &&
    subdivisionQuantifier == other.subdivisionQuantifier;
}

juce::String&  operator<< (juce::String& str, MuseSoundsEvent &event) {
    str += "timestamp = " + String(event.positionInSamples);
    if (event.newTimeSignature.has_value()) {
        TimeSignatureInfo ts = *event.newTimeSignature;
        str += ", beatsPerMeasure = " + String(ts.beatsPerMeasure);
        str += ", subdivisionQuantifier = " + String(ts.subdivisionQuantifier);
    }
    if (event.newTempo.has_value()) {
        str += ", newTempo = " + String(*event.newTempo);
    }
    
    if (event.noteInfo.has_value()) {
        NoteInfo noteInfo = *event.noteInfo;
        str += ", note = " + String(noteInfo.noteNumber) + ", velo=" + (String)(noteInfo.velocity) + ", length=" + (String)(noteInfo.lengthInSamples);
    }
    return str;
}


bool MuseSoundsEvent::operator<(const MuseSoundsEvent& other) const {
    return positionInSamples <  other.positionInSamples;
}

bool MuseSoundsEvent::operator>(const MuseSoundsEvent& other) const {
    return positionInSamples >  other.positionInSamples;
}




bool MuseSoundsEvent::operator==(const MuseSoundsEvent& other) const {
    
    if (positionInSamples != other.positionInSamples) {
        return false;
    }
    
    if (! mse::optionalsEqual(noteInfo, other.noteInfo)) {
        return false;
    }
    
    if (!  mse::optionalsEqual(newTimeSignature, other.newTimeSignature)) {
        return false;
    }
    std::function<bool(float&, float&)> comp = [](float &v1, float &v2) {
        return mse::approx_equal(v1, v2);
    };
    
    return mse::optionalsEqual(newTempo, other.newTempo, comp);
  
}





