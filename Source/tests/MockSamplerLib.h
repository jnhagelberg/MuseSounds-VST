//
//  MockSamplerLib.hpp
//  MuseSoundsExplorer
//
//  Created by Jeff Hagelberg on 1/11/24.
//

#ifndef MockSamplerLib_hpp
#define MockSamplerLib_hpp

#include "../sampler/ISamplerLib.h"
#include "../sampler/MuseSamplerInstrument.h"

class MockSamplerLib : public ISamplerLib {
public:
    MockSamplerLib();
    virtual ~MockSamplerLib();
    ms_Result process(ms_MuseSampler sampler, ms_OutputBuffer buffer, long long nSamples) override;
    ms_Result processOffline(ms_MuseSampler sampler, ms_OutputBuffer buffer) override;
    ms_Result startOfflineMode(ms_MuseSampler sampler, double sampleRate) override;
    ms_Result stopOfflineMode(ms_MuseSampler sampler) override;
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
    void clearStats();
    int getNumNoteOffCalls() const;
    int getNumNoteOnCalls() const;
    int getNumProcessCalls() const;
    bool sustainOn(ms_MuseSampler, ms_Track track, long long timestamp) override;
    bool sustainOff(ms_MuseSampler, ms_Track track, long long timestamp) override;
    void setCurrentPosition(ms_MuseSampler sampler, long long samples) override;

private:
    int noteOffCalls = 0;
    int noteOnCalls = 0;
    int processCalls = 0;
    std::unordered_set<int> notesOn;
    ms_MuseSampler sampler = (ms_MuseSampler)30;
    ms_Track track = (ms_MuseSampler)30;
    
};

#endif /* MockSamplerLib_hpp */
