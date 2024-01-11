//
//  MockSamplerLib.hpp
//  MuseSoundsExplorer
//
//  Created by Jeff Hagelberg on 1/11/24.
//

#ifndef MockSamplerLib_hpp
#define MockSamplerLib_hpp

#include "ISamplerLib.h"
#include "MuseSamplerInstrument.h"

class MockSamplerLib : public ISamplerLib {
public:
    MockSamplerLib();
    ms_Result process(ms_MuseSampler sampler, ms_OutputBuffer buffer, int nSamples) override;
    void destroy(ms_MuseSampler sampler) override;
    ms_MuseSampler create() override;
    void clearScore(ms_MuseSampler sampler) override;
    bool startAuditionNote(ms_MuseSampler sampler, ms_Track track, ms_AuditionStartNoteEvent_2 &event) override;
    ms_Result stopAuditionNote(ms_MuseSampler sampler, ms_Track track, ms_AuditionStopNoteEvent &event) override;
    void allNotesOff(ms_MuseSampler sampler) override;
    ms_Result initSampler(ms_MuseSampler sampler, double sampleRate, int expectedSamplesPerBlock, int numChannels) override;
    void setPlaying(ms_MuseSampler sampler, bool value) override;
    void finalizeTrack(ms_MuseSampler sampler, ms_Track track) override;
    void clearTrack(ms_MuseSampler sampler, ms_Track track) override;
    ms_Track addTrack(ms_MuseSampler sampler, int instrumentId) override;
    InstrumentList readInstrumentList() override;
private:
//    enum EventType {
//        NOTE_ON,
//        NOTE_OFF;
//    }
//    struct InternalEvent {
//        EventType eventType;
//        int noteNumber;
//        int sampleNumber;
//    }
    std::unordered_set<int> notesOn;
//    std::vector<InternalEvent> activeEvents;
//    int nextProcessSampleNumber = 0;
    ms_MuseSampler sampler = (ms_MuseSampler)30;
    ms_Track track = (ms_MuseSampler)30;
    
};

#endif /* MockSamplerLib_hpp */
