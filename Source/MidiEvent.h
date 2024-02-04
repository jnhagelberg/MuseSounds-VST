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
    //bool operator() (const MidiEvent& left, const MidiEvent &right) const;
    bool operator<(const MidiEvent& left) const;
    /*
    bool operator() (const MyClass & left, const MyClass & right)
        {
            return left.key < right.key;
        }
        bool operator() (const MyClass & left, float right)
        {
            return left.key < right;
        }
        bool operator() (float left, const MyClass & right)
        {
            return left < right.key;
        }
     */
};


using EventIterator = std::vector<const MidiEvent>::iterator;

struct PlaybackInfo {
    float tempo;
    int beatsPerMeasure;
};


class BeatIterator {
public:
    void advance(float nBeats);
    float getMeasureNumber();
    int getSampleNumber();
private:
    double m_sampleRate;
    EventIterator *m_it;
    int m_curBeatsPerMeasure;
    float m_curBeatsPerMinute;
    inline int getSamplesPerBeat();
    
};

class MidiData {
public:
    
//    PlaybackInfo getPlaybackInfo(std::vector<const MidiEvent>::iterator &currentPosition, int defaultBeatsPerMeasure, float defaultTempo);
    
    BeatIterator getBeatIterator(unsigned long long positionInSamples, int defaultBeatsPerMeasure, float defaultTempo);
    std::optional<EventIterator> findLastEventBefore(unsigned long long positionInSamples);
    EventIterator cend();
    //float getSamplesPerBeat(unsigned long long positionInSamples);
    //float getMeasureNumber(unsigned long long positionInSamples);
    //unsigned long long getSamples(float measureNumber); //should use sparingly, get sample numbers incrementally
    void addEvent(MidiEvent &event);
    void setLengthInSamples(unsigned long long);
    void setSampleRate(double sampleRate);
    PlaybackInfo getPlaybackInfo(EventIterator &currentPosition, int defaultBeatsPerMeasure, float defaultTempo);
private:
    double m_sampleRate;
    unsigned long long m_lengthInSamples;

    //events must be in order by position
    std::vector<MidiEvent> m_events;
};

#endif /* MidiEvent_hpp */
