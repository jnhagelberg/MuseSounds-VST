//
//  ISamplerLib.h
//  MUSE_SOUNDS_EXPLORER
//
//  Created by Jeff Hagelberg on 1/11/24.
//

#ifndef ISamplerLib_h
#define ISamplerLib_h

#include "libhandler.h"
#include "MuseSamplerInstrument.h"

class ISamplerLib {
public:
    virtual ms_Result process(ms_MuseSampler sampler, ms_OutputBuffer buffer, long long nSamples) = 0;
    

    virtual ms_Result processOffline(ms_MuseSampler sampler, ms_OutputBuffer buffer) = 0;

    virtual void destroy(ms_MuseSampler sampler) = 0;

    virtual ms_Result startOfflineMode(ms_MuseSampler ms, double sample_rate) = 0;

    virtual ms_Result stopOfflineMode(ms_MuseSampler ms) = 0;

    virtual ms_MuseSampler create() = 0;
    
    virtual void clearScore(ms_MuseSampler sampler) = 0;
    
    virtual bool startAuditionNote(ms_MuseSampler sampler, ms_Track track, ms_AuditionStartNoteEvent_2 &event) = 0;
    
    virtual ms_Result stopAuditionNote(ms_MuseSampler sampler, ms_Track track, ms_AuditionStopNoteEvent &event) = 0;
    
    virtual void allNotesOff(ms_MuseSampler sampler) = 0;
    
    virtual ms_Result initSampler(ms_MuseSampler sampler, double sampleRate, int expectedSamplesPerBlock, int numChannels) = 0;
    
    virtual void setPlaying(ms_MuseSampler sampler, bool value) = 0;
    
    virtual void setCurrentPosition(ms_MuseSampler sampler, long long samples) = 0;
    
    virtual bool sustainOn(ms_MuseSampler, ms_Track track, long long timestamp) = 0;
    
    virtual bool sustainOff(ms_MuseSampler, ms_Track track, long long timestamp) = 0;
    
    virtual void finalizeTrack(ms_MuseSampler sampler, ms_Track track) = 0;
    
    virtual void clearTrack(ms_MuseSampler sampler, ms_Track track) = 0;
    
    virtual ms_Track addTrack(ms_MuseSampler sampler, int instrumentId) = 0;
    
    

    /**
     *  Reads the list of available instruments from the MuseSounds library
     */
    virtual InstrumentList readInstrumentList() = 0;

    /**
     * Gets the avaiilable instruments, grouped by MuseSounds package
     */
    InstrumentGroupings getGroupedInstruments();
};

#endif /* ISamplerLib_h */
