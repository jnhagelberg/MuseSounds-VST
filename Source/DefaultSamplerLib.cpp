//
//  DefaultSamplerLib.cpp
//  MuseSoundsExplorer
//
//  Created by Jeff Hagelberg on 1/11/24.
//

#include "DefaultSamplerLib.h"
#include "MuseSamplerResolver.h"

DefaultSamplerLib::DefaultSamplerLib(MuseSamplerLibHandlerPtr ptr) : libPtr(ptr) {
    
}

ms_Result DefaultSamplerLib::process(ms_MuseSampler sampler, ms_OutputBuffer buffer, int nSamples) {
    return libPtr->process(sampler, buffer, nSamples);
}

void DefaultSamplerLib::destroy(ms_MuseSampler sampler) {
    libPtr->destroy(sampler);
}

ms_MuseSampler DefaultSamplerLib::create() {
    return libPtr->create();
}

void DefaultSamplerLib::clearScore(ms_MuseSampler sampler) {
    libPtr->clearScore(sampler);
}

bool DefaultSamplerLib::startAuditionNote(ms_MuseSampler sampler, ms_Track track, ms_AuditionStartNoteEvent_2 &event) {
    return libPtr->startAuditionNote(sampler, track, event);
}

ms_Result DefaultSamplerLib::stopAuditionNote(ms_MuseSampler sampler, ms_Track track, ms_AuditionStopNoteEvent &event) {
    return libPtr->stopAuditionNote(sampler, track, event);
}

void DefaultSamplerLib::allNotesOff(ms_MuseSampler sampler) {
    libPtr->allNotesOff(sampler);
}

ms_Result DefaultSamplerLib::initSampler(ms_MuseSampler sampler, double sampleRate, int expectedSamplesPerBlock, int numChannels) {
    return libPtr->initSampler(sampler, sampleRate, expectedSamplesPerBlock, numChannels);
    
}
void DefaultSamplerLib::setPlaying(ms_MuseSampler sampler, bool value) {
    libPtr->setPlaying(sampler, value);
}

void DefaultSamplerLib::finalizeTrack(ms_MuseSampler sampler, ms_Track track) {
    libPtr->finalizeTrack(sampler, track);
}

void DefaultSamplerLib::clearTrack(ms_MuseSampler sampler, ms_Track track) {
    libPtr->clearTrack(sampler, track);
}

ms_Track DefaultSamplerLib::addTrack(ms_MuseSampler sampler, int instrumentId) {
    return libPtr->addTrack(sampler, instrumentId);
}

InstrumentList DefaultSamplerLib::readInstrumentList() {
    return MuseSamplerResolver::readInstrumentList(libPtr);
}

InstrumentGroupings DefaultSamplerLib::getGroupedInstruments() {
    return MuseSamplerResolver::getGroupedInstruments(libPtr);
}
