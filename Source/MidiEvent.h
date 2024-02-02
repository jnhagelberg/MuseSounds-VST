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
    unsigned long long positionInSamples;
    std::optional<NoteInfo> noteInfo;
    std::optional<float> newTempo;
    std::optional<float> newBeatsPerMeasure;
    
    //Overloads < for use in sorting
    bool operator<(const MidiEvent& other) const noexcept;
};

struct PlaybackInfo {
    float tempo;
    int beatsPerMeasure;
};

class MidiData {
public:
    PlaybackInfo getPlaybackInfo(std::vector<const MidiEvent>::iterator &currentPosition, int defaultBeatsPerMeasure, float defaultTempo);
    BeatIterator getBeatIterator(unsigned long long positionInSamples, int defaultBeatsPerMeasure, float defaultTempo);
    std::vector<const MidiEvent>::iterator findLastEventBefore(unsigned long long positionInSamples);
    float getSamplesPerBeat(unsigned long long positionInSamples);
    float getMeasureNumber(unsigned long long positionInSamples);
    unsigned long long getSamples(float measureNumber); //should use sparingly, get sample numbers incrementally
    void addEvent(MidiEvent &event);
    void setLengthInSamples(unsigned long long);
    void setSampleRate(double sampleRate);
    
    
    class BeatIterator {
    private:
        double m_sampleRate;
        std::vector<MidiEvent>::iterator *m_it;
        int m_curBeatsPerMeasure;
        float m_curBeatsPerMinute;
        inline int getSamplesPerBeat();
    public:
        void advance(float nBeats);
        float getMeasureNumber();
        int getSampleNumber();
    }
private:
    double m_sampleRate;
    unsigned long long m_lengthInSamples;
    
    //events must be in order by position
    std::vector<MidiEvent> m_events;
};

#endif /* MidiEvent_hpp */
