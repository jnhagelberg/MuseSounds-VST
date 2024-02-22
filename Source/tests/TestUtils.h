//
//  TestUtils.h
//  MUSE_SOUNDS_EXPLORER
//
//  Created by Jeff Hagelberg on 1/11/24.
//

#ifndef TestUtils_h
#define TestUtils_h

#include "../midi/MuseSoundsEvent.h"

enum Note : int {
    A0 = 21,
    B_FLAT_0 = 22,
    B0 = 23,
    C1 = 24,
    D1 = 26,
    E1 = 28,
    F1 = 29,
    G1 = 31,
    A1 = 33,
    B1 = 35,
    C2 = 36,
    D2 = 38,
    C3 = 48,
    D3 = 50,
    C4 = 60,
    C5 = 72,
    MIN=0,
    MAX=127
};

enum MidiChennel {
    ONE = 1,
    tWO = 2,
    THREE = 3,
    FOUR = 4,
    FIVE = 5,
    SIX = 6,
    SEVER = 7,
    EIGHT = 8,
    NINE = 9,
    TEN = 10,
    ELEVEN = 11,
    TWELVE = 12
};

inline std::shared_ptr<MuseSoundsEvent> createNoteEvent(unsigned long long time, Note note) {
    std::shared_ptr<MuseSoundsEvent> event = std::make_shared<MuseSoundsEvent>();
    NoteInfo noteInfo;
    noteInfo.noteNumber = note;
    noteInfo.velocity = 60;
    noteInfo.lengthInSamples = 5000;
    event->positionInSamples = time;
    event->noteInfo = noteInfo;
    return event;
}

inline std::shared_ptr<MuseSoundsEvent> createTimeSignatureEvent(unsigned long long time, int beatsPerMeasure, int subdivisionQuantifier) {
    std::shared_ptr<MuseSoundsEvent> event = std::make_shared<MuseSoundsEvent>();
    TimeSignatureInfo info;
    info.beatsPerMeasure = beatsPerMeasure;
    info.subdivisionQuantifier = subdivisionQuantifier;;
    event->positionInSamples = time;
    event->newTimeSignature = info;
    return event;
}

inline std::shared_ptr<MuseSoundsEvent> createTimeSignatureEvent(unsigned long long time, int beatsPerMeasure) {
    std::shared_ptr<MuseSoundsEvent> event = std::make_shared<MuseSoundsEvent>();
    TimeSignatureInfo info;
    info.beatsPerMeasure = beatsPerMeasure;
    info.subdivisionQuantifier = 4;
    event->positionInSamples = time;
    event->newTimeSignature = info;
    return event;
}

inline std::shared_ptr<MuseSoundsEvent> createTempoEvent(unsigned long long time, double tempo) {
    std::shared_ptr<MuseSoundsEvent> event = std::make_shared<MuseSoundsEvent>();
    event->positionInSamples = time;
    event->newTempo = tempo;
    return event;
}

//note:  all methods must be declared as inline

#endif /* TestUtils_h */
