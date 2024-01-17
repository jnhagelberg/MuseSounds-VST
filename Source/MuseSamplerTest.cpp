//
//  MuseSoundsAudioProcessorTest.cpp
//  MuseSoundsExplorer
//
//  Created by Jeff Hagelberg on 1/7/24.
//

#include <stdio.h>

#include <JuceHeader.h>

#include "RealTimeMuseSampler.h"
#include "MuseSamplerResolver.h"
#include "DefaultSamplerLib.h"
#include "MockSamplerLib.h"
class MuseSamplerTest  : public juce::UnitTest
{
public:
    MuseSamplerTest()  : juce::UnitTest ("Tests for MuseSampler") {}
    MuseSamplerResolver resolver;
//    MuseSamplerLibHandlerPtr ptr;
    std::shared_ptr<MockSamplerLib> mockLib = std::make_shared<MockSamplerLib>();
    InstrumentList list;
    
    void runTest() override
    {
        resolver.init();
//        ptr = resolver.getMuseSoundsLibPointer();
    
        list = mockLib->readInstrumentList();
        
        this->beginTest ("testInitiallySetSampleRateWithNoInstrumentSet");
        testInitiallySetSampleRateWithNoInstrumentSet();
        
        this->beginTest ("testInitiallySetSampleRateWithInstrumentSet");
        testInitiallySetSampleRateWithInstrumentSet();
        
        this->beginTest ("testChangeSampleRateWithNoInstrumentSet");
        testChangeSampleRateWithNoInstrumentSet();
        
        this->beginTest ("testChangeSampleRateWithInstrumentSet");
        testChangeSampleRateWithInstrumentSet();
        
        this->beginTest ("testChangeSampleRateWithNoInstrumentSetIsNoop");
        testChangeSampleRateWithNoInstrumentSetIsNoop();
        
        this->beginTest ("testChangeSampleRateWithInstrumentSetIsNoop");
        testChangeSampleRateWithInstrumentSetIsNoop();
        
        this->beginTest ("setInstrumentChangeIsNoopWhenSampleRateSet");
        setInstrumentChangeIsNoopWhenSampleRateSet();
        
        this->beginTest ("setInstrumentChangeIsNoopWhenSampleRateUnSet");
        setInstrumentChangeIsNoopWhenSampleRateUnSet();
        
        this->beginTest ("setInstrumentChangeWhenSampleRateSet");
        setInstrumentChangeWhenSampleRateSet();
        
        this->beginTest ("setInstrumentChangeWhenSampleRateUnSet");
        setInstrumentChangeWhenSampleRateUnSet();
    }
    
    void testInitiallySetSampleRateWithNoInstrumentSet() {
        std::shared_ptr<RealTimeMuseSampler> sampler = createSampler();
        sampler->setCurrentPlaybackSampleRate(2, 512, 41000);
        expect(sampler->isSamplerInitialized());
        expect(!sampler->isTrackInitialized());
        expectEquals(sampler->getSelectedInstrumentId(), -1);
        sampler->onInstrumentChanged(list.at(0));
        expectEquals(sampler->getSelectedInstrumentId(), list.at(0).instrumentId);
        expect(sampler->isTrackInitialized());
 
    }
    
    void testInitiallySetSampleRateWithInstrumentSet() {
        std::shared_ptr<RealTimeMuseSampler> sampler = createSampler();
        expectEquals(sampler->getSelectedInstrumentId(), -1);
        sampler->onInstrumentChanged(list.at(0));
        expectEquals(sampler->getSelectedInstrumentId(), list.at(0).instrumentId);
        expect(!sampler->isSamplerInitialized());
        expect(!sampler->isTrackInitialized());

        sampler->setCurrentPlaybackSampleRate(2, 512, 41000);
        expect(sampler->isSamplerInitialized());
        expect(sampler->isTrackInitialized());
 
    }
    
    void testChangeSampleRateWithNoInstrumentSet() {
        std::shared_ptr<RealTimeMuseSampler> sampler = createSampler();
        sampler->setCurrentPlaybackSampleRate(2, 512, 41000);
        expect(sampler->isSamplerInitialized());
        expect(!sampler->isTrackInitialized());
        sampler->setCurrentPlaybackSampleRate(2, 512, 48000);
        expect(sampler->isSamplerInitialized());
        expect(!sampler->isTrackInitialized());
        expectEquals(sampler->getSelectedInstrumentId(), -1);
        sampler->onInstrumentChanged(list.at(0));
        expectEquals(sampler->getSelectedInstrumentId(), list.at(0).instrumentId);
        expect(sampler->isTrackInitialized());
 
    }
    
    void testChangeSampleRateWithInstrumentSet() {
        std::shared_ptr<RealTimeMuseSampler> sampler = createSampler();
        expectEquals(sampler->getSelectedInstrumentId(), -1);
        sampler->onInstrumentChanged(list.at(0));
        expectEquals(sampler->getSelectedInstrumentId(), list.at(0).instrumentId);
        expect(!sampler->isSamplerInitialized());
        expect(!sampler->isTrackInitialized());

        sampler->setCurrentPlaybackSampleRate(2, 512, 41000);
        expect(sampler->isSamplerInitialized());
        expect(sampler->isTrackInitialized());
        
        sampler->setCurrentPlaybackSampleRate(2, 512, 48000);
        expect(sampler->isSamplerInitialized());
        expect(sampler->isTrackInitialized());
    }
    
    void testChangeSampleRateWithNoInstrumentSetIsNoop() {
        std::shared_ptr<RealTimeMuseSampler> sampler = createSampler();
        sampler->setCurrentPlaybackSampleRate(2, 512, 41000);
        expect(sampler->isSamplerInitialized());
        expect(!sampler->isTrackInitialized());
        sampler->setCurrentPlaybackSampleRate(2, 512, 41000);
        expect(sampler->isSamplerInitialized());
        expect(!sampler->isTrackInitialized());
        expectEquals(sampler->getSelectedInstrumentId(), -1);
        sampler->onInstrumentChanged(list.at(0));
        expectEquals(sampler->getSelectedInstrumentId(), list.at(0).instrumentId);
        expect(sampler->isTrackInitialized());
 
    }
    
    void testChangeSampleRateWithInstrumentSetIsNoop() {
        std::shared_ptr<RealTimeMuseSampler> sampler = createSampler();
        expectEquals(sampler->getSelectedInstrumentId(), -1);
        sampler->onInstrumentChanged(list.at(0));
        expectEquals(sampler->getSelectedInstrumentId(), list.at(0).instrumentId);
        expect(!sampler->isSamplerInitialized());
        expect(!sampler->isTrackInitialized());

        sampler->setCurrentPlaybackSampleRate(2, 512, 41000);
        expect(sampler->isSamplerInitialized());
        expect(sampler->isTrackInitialized());
        
        sampler->setCurrentPlaybackSampleRate(2, 512, 41000);
        expect(sampler->isSamplerInitialized());
        expect(sampler->isTrackInitialized());
    }
    
    void setInstrumentChangeIsNoopWhenSampleRateSet() {
        std::shared_ptr<RealTimeMuseSampler> sampler = createSampler();
        expectEquals(sampler->getSelectedInstrumentId(), -1);
        sampler->setCurrentPlaybackSampleRate(2, 512, 41000);
        expect(sampler->isSamplerInitialized());
        expect(!sampler->isTrackInitialized());
        expectEquals(sampler->getSelectedInstrumentId(), -1);
        sampler->onInstrumentChanged(list.at(0));
        expectEquals(sampler->getSelectedInstrumentId(), list.at(0).instrumentId);
        expect(sampler->isSamplerInitialized());
        expect(sampler->isTrackInitialized());
        sampler->onInstrumentChanged(list.at(0));
        expectEquals(sampler->getSelectedInstrumentId(), list.at(0).instrumentId);
        expect(sampler->isSamplerInitialized());
        expect(sampler->isTrackInitialized());
    }
    
    void setInstrumentChangeIsNoopWhenSampleRateUnSet() {
        std::shared_ptr<RealTimeMuseSampler> sampler = createSampler();
        expectEquals(sampler->getSelectedInstrumentId(), -1);
        sampler->onInstrumentChanged(list.at(0));
        expectEquals(sampler->getSelectedInstrumentId(), list.at(0).instrumentId);
        expect(!sampler->isSamplerInitialized());
        expect(!sampler->isTrackInitialized());
        sampler->onInstrumentChanged(list.at(0));
        expectEquals(sampler->getSelectedInstrumentId(), list.at(0).instrumentId);
        expect(!sampler->isSamplerInitialized());
        expect(!sampler->isTrackInitialized());
    }

    
    void setInstrumentChangeWhenSampleRateSet() {
        std::shared_ptr<RealTimeMuseSampler> sampler = createSampler();
        expectEquals(sampler->getSelectedInstrumentId(), -1);
        sampler->setCurrentPlaybackSampleRate(2, 512, 41000);
        expect(sampler->isSamplerInitialized());
        expect(!sampler->isTrackInitialized());
        expectEquals(sampler->getSelectedInstrumentId(), -1);
        sampler->onInstrumentChanged(list.at(0));
        expectEquals(sampler->getSelectedInstrumentId(), list.at(0).instrumentId);
        expect(sampler->isSamplerInitialized());
        expect(sampler->isTrackInitialized());
        sampler->onInstrumentChanged(list.at(1));
        expectEquals(sampler->getSelectedInstrumentId(), list.at(1).instrumentId);
        expect(sampler->isSamplerInitialized());
        expect(sampler->isTrackInitialized());
    }
    
    void setInstrumentChangeWhenSampleRateUnSet() {
        std::shared_ptr<RealTimeMuseSampler> sampler = createSampler();
        expectEquals(sampler->getSelectedInstrumentId(), -1);
        sampler->onInstrumentChanged(list.at(0));
        expectEquals(sampler->getSelectedInstrumentId(), list.at(0).instrumentId);
        expect(!sampler->isSamplerInitialized());
        expect(!sampler->isTrackInitialized());
        sampler->onInstrumentChanged(list.at(1));
        expectEquals(sampler->getSelectedInstrumentId(), list.at(1).instrumentId);
        expect(!sampler->isSamplerInitialized());
        expect(!sampler->isTrackInitialized());
    }
    
    std::shared_ptr<RealTimeMuseSampler> createSampler() {
//        std::shared_ptr<DefaultSamplerLib> samplerLib = std::make_shared<DefaultSamplerLib>(ptr);
        return std::make_shared<RealTimeMuseSampler>(mockLib);
    }

   
};
 
// Creating a static instance will automatically add the instance to the array
// returned by UnitTest::getAllTests(), so the test will be included when you call
// UnitTestRunner::runAllTests()
static MuseSamplerTest test;
