//
//  MockSamplerLib.cpp
//  MuseSoundsExplorer
//
//  Created by Jeff Hagelberg on 1/11/24.
//

#include "MockSamplerLib.h"

MockSamplerLib::MockSamplerLib() {
    
}

ms_Result MockSamplerLib::process(ms_MuseSampler sampler, ms_OutputBuffer buffer, int nSamples) {
 
    for(int i = 0; i < nSamples; i++) {
        auto it = notesOn.cbegin();
        while(it != notesOn.cend()) {
            buffer._channels[0][i] += *it;
            it++;
        }
    }
    processCalls++;
    return ms_Result_OK;
}

void MockSamplerLib::destroy(ms_MuseSampler sampler) {
    
}

ms_MuseSampler MockSamplerLib::create() {
    return sampler;
}

void MockSamplerLib::clearScore(ms_MuseSampler sampler) {
    
}

bool MockSamplerLib::startAuditionNote(ms_MuseSampler sampler, ms_Track track, ms_AuditionStartNoteEvent_2 &event) {
    notesOn.insert(event._pitch);
    noteOnCalls++;
    return true;
}

ms_Result MockSamplerLib::stopAuditionNote(ms_MuseSampler sampler, ms_Track track, ms_AuditionStopNoteEvent &event) {
    notesOn.erase(event._pitch);
    noteOffCalls++;
    return ms_Result_OK;
}


void MockSamplerLib::allNotesOff(ms_MuseSampler sampler) {
    
}

ms_Result MockSamplerLib::initSampler(ms_MuseSampler sampler, double sampleRate, int expectedSamplesPerBlock, int numChannels) {
    return ms_Result_OK;

}

void MockSamplerLib::setPlaying(ms_MuseSampler sampler, bool value) {
    //nothing to do
}

void MockSamplerLib::finalizeTrack(ms_MuseSampler sampler, ms_Track track) {
    //nothing to do
}

void MockSamplerLib::clearTrack(ms_MuseSampler sampler, ms_Track track) {
    //nothing to do
}

ms_Track MockSamplerLib::addTrack(ms_MuseSampler sampler, int instrumentId) {
    return track;
}

InstrumentList MockSamplerLib::readInstrumentList() {
    InstrumentList result;
  
    MuseSamplerInstrument inst1;
    inst1.instrumentId=0;
    inst1.instrumentName="Violin";
    inst1.instrumentPackageName="Muse Strings";
    result.push_back(inst1);

 
    
    MuseSamplerInstrument inst2;
    inst2.instrumentId=1;
    inst2.instrumentName="Viola";
    inst2.instrumentPackageName="Muse Strings";
    result.push_back(inst2);
    
    return result;
}

void MockSamplerLib::clearStats() {
    this->noteOnCalls = 0;
    this->noteOffCalls = 0;
    this->processCalls = 0;
}

int MockSamplerLib::getNumNoteOffCalls() const {
    return this->noteOffCalls;
}

int MockSamplerLib::getNumNoteOnCalls() const {
    return this->noteOnCalls;
    
}
int MockSamplerLib::getNumProcessCalls() const {
    return this->processCalls;
}

bool MockSamplerLib::sustainOn(ms_MuseSampler, ms_Track track, long long timestamp) {
    return true;
}

bool MockSamplerLib::sustainOff(ms_MuseSampler, ms_Track track, long long timestamp) {
    return true;
}

void MockSamplerLib::setCurrentPosition(ms_MuseSampler sampler, long long samples) {

}

