//
//  DefaultSamplerLib.cpp
//  MuseSoundsExplorer
//
//  Created by Jeff Hagelberg on 1/11/24.
//

#include "DefaultSamplerLib.h"
#include "MuseSamplerResolver.h"
#include "../utils/Utilities.h"

/* static */ MSELogger DefaultSamplerLib::LOGGER = MSELogger("DefaultSamplerLib", LogLevel::FINEST);
/* static */ std::weak_ptr<DefaultSamplerLib> DefaultSamplerLib::m_instance;

/* static */ std::shared_ptr<DefaultSamplerLib> DefaultSamplerLib::getInstance() {

    static std::mutex mutex;
    static bool hasInstance;
    
    while (true) {
       std::scoped_lock lk(mutex);

       std::shared_ptr<DefaultSamplerLib> shared = m_instance.lock();
        
       if (shared) {
           return shared;
       }
        
       if (hasInstance) {
           // allow deleters to make progress and try again
           continue;
       }

       hasInstance = true;
       shared.reset(new DefaultSamplerLib(), [](DefaultSamplerLib* ptr){
           std::scoped_lock lk2(mutex);
           delete ptr;
           hasInstance = false;
       });
        
       m_instance = shared;
       return shared;
   }
}

DefaultSamplerLib::DefaultSamplerLib() {
    LOGGER.finest("Creating DefaultSamplerLib");
    MuseSamplerResolver resolver;
    resolver.init();
    this->libPtr =  resolver.getMuseSoundsLibPointer();
}

DefaultSamplerLib::~DefaultSamplerLib() {
    LOGGER.finest("Destroying DefaultSamplerLib");
}

MuseSamplerLibHandlerPtr DefaultSamplerLib::getLibHandlerPtr() {
    return libPtr;
}

ms_Result DefaultSamplerLib::startOfflineMode(ms_MuseSampler sampler, double sampleRate) {
    return libPtr->startOfflineMode(sampler, sampleRate);
}

ms_Result DefaultSamplerLib::stopOfflineMode(ms_MuseSampler sampler) {
    return libPtr->stopOfflineMode(sampler);
}

ms_Result DefaultSamplerLib::processOffline(ms_MuseSampler sampler, ms_OutputBuffer buffer) {
    return libPtr->processOffline(sampler, buffer);
}

ms_Result DefaultSamplerLib::process(ms_MuseSampler sampler, ms_OutputBuffer buffer, long long nSamples) {
    return libPtr->process(sampler, buffer, nSamples);
    
    
}

void DefaultSamplerLib::destroy(ms_MuseSampler sampler) {
    libPtr->destroy(sampler);
    LOGGER.finest("Destroyed ms_MuseSampler " + mse::int_to_hex(sampler));
}

ms_MuseSampler DefaultSamplerLib::create() {

    ms_MuseSampler result =  libPtr->create();
    LOGGER.finest("Created ms_MuseSampler " + mse::int_to_hex(result));
    return result;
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
    ms_Track result = libPtr->addTrack(sampler, instrumentId);
    LOGGER.finest("Created ms_Track " + mse::int_to_hex(result));
    return result;
}

bool DefaultSamplerLib::sustainOn(ms_MuseSampler sampler, ms_Track track, long long timestamp) {
    return libPtr->addPedalEvent(sampler, track, timestamp, 1.0);
}

bool DefaultSamplerLib::sustainOff(ms_MuseSampler sampler, ms_Track track, long long timestamp) {
    return libPtr->addPedalEvent(sampler, track, timestamp, 0.0);
}

void DefaultSamplerLib::setCurrentPosition(ms_MuseSampler sampler, long long samples) {
    libPtr->setPosition(sampler, samples);
}

InstrumentList DefaultSamplerLib::readInstrumentList() {
    InstrumentList result;

    if (!libPtr) {
        return result;
    }

    auto instrumentList = libPtr->getInstrumentList();
    while (auto instrument = libPtr->getNextInstrument(instrumentList))
    {
        MuseSamplerInstrument toAdd;
        int instrumentId = libPtr->getInstrumentId(instrument);
        toAdd.instrumentId = instrumentId;
        
        String instrumentName = String::fromUTF8(libPtr->getInstrumentName(instrument));
        toAdd.instrumentName = instrumentName;
        
        String instrumentPackageName = String::fromUTF8(libPtr->getInstrumentCategory(instrument));
        toAdd.instrumentPackageName = instrumentPackageName;

        std::cout << "instrumentId: " << instrumentId << "\n";
        std::cout << "instrumentName: " << instrumentName << "\n";
        std::cout << "instrumentPackageName: " << instrumentPackageName << "\n";
        std::cout << "\n";
        result.push_back(std::move(toAdd));
    }

    return result;

}
