//
//  DefaultSamplerLib.hpp
//  MuseSoundsExplorer
//
//  Created by Jeff Hagelberg on 1/11/24.
//

#ifndef DefaultSamplerLib_h
#define DefaultSamplerLib_h

#include "ISamplerLib.h"
#include "MuseSamplerInstrument.h"

class DefaultSamplerLib : public ISamplerLib {
public:
    DefaultSamplerLib(MuseSamplerLibHandlerPtr ptr);
    virtual ~DefaultSamplerLib();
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
    bool sustainOn(ms_MuseSampler, ms_Track track, long long timestamp) override;
    bool sustainOff(ms_MuseSampler, ms_Track track, long long timestamp) override;
    void setCurrentPosition(ms_MuseSampler sampler, long long sampless) override;
private:
    MuseSamplerLibHandlerPtr libPtr;
};

#endif /* DefaultSamplerLib_hpp */
