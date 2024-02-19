//
//  MuseSoundsAudioProcessorTest.cpp
//  MuseSoundsExplorer
//
//  Created by Jeff Hagelberg on 1/7/24.
//

#include <stdio.h>

#include <JuceHeader.h>

#include "../plugin/MuseSoundsAudioProcessor.h"
#include "MockSamplerLib.h"
#include "../sampler/DefaultSamplerLib.h"

class MuseSoundsAudioProcessorTest  : public juce::UnitTest
{
public:
    MuseSoundsAudioProcessorTest()  : juce::UnitTest ("Tests for MuseSoundsAudioProcessor") {}
    
    ~MuseSoundsAudioProcessorTest() override {
    }
    
    void runTest() override
    {
        
        //the tests require a message manager to be present
        juce::MessageManager::getInstance();
        
        this->beginTest ("testCreateProcessor");
        testCreateProcessor();
        
        this->beginTest ("testCreateAndInitializeTwoProcessors");
        testCreateAndInitializeTwoProcessors();
        
        this->beginTest ("testUsingSameLibInstance");
        testUsingSameLibInstance();
        
        this->beginTest("Test set sample rate multiple times");
        testSetSampleRateMultipleTimes();
        
        //in testing with LogicPro, sammplePosition always equals timeStamp
        this->beginTest ("testCanProcessEventWithNoEvents");
        testCanProcessEventWithNoEvents();
        
        this->beginTest ("testCanProcessEventWithOneEvent");
        testCanProcessEventWithOneEvent();
        
        
        this->beginTest ("testCanProcessEventWithTwoEvents");
        testCanProcessEventWithTwoEvents();
        
        this->beginTest ("testCanProcessEventWithThreeEvents");
        testCanProcessEventWithThreeEvents();
        
        juce::MessageManager::deleteInstance();
        DeletedAtShutdown::deleteAll();
    }
    
    std::shared_ptr<MockSamplerLib> createMockLib() {
        return std::make_shared<MockSamplerLib>();
    }
    
    //TODO: allow mocking of MuseSampler
    
    void testCreateProcessor() {
        MuseSoundsAudioProcessor * processor = dynamic_cast<MuseSoundsAudioProcessor *>(createPluginFilter());
        expectGreaterThan(processor->getNumPrograms(), 0);
        delete processor;
        Logger* current = Logger::getCurrentLogger();
        Logger::setCurrentLogger(nullptr);
        if (current != nullptr) {
            delete current;
        }
    }
    
    void testUsingSameLibInstance() {
       
        std::shared_ptr<DefaultSamplerLib> lib = DefaultSamplerLib::getInstance();
        MuseSoundsAudioProcessor * processor1 = new MuseSoundsAudioProcessor(lib);
        MuseSoundsAudioProcessor * processor2 = new MuseSoundsAudioProcessor(lib);
        
        processor1->prepareToPlay(48000, 4096);
        processor2->prepareToPlay(48000, 4096);
        
        delete processor1;
        delete processor2;
    }
 
    void testCreateAndInitializeTwoProcessors() {
        MuseSoundsAudioProcessor * processor1 = dynamic_cast<MuseSoundsAudioProcessor *>(createPluginFilter());
        MuseSoundsAudioProcessor * processor2 = dynamic_cast<MuseSoundsAudioProcessor *>(createPluginFilter());
        processor1->prepareToPlay(48000, 4096);
        processor2->prepareToPlay(48000, 4096);
        delete processor1;
        delete processor2;
    }
    
    
    void testSetSampleRateMultipleTimes() {
        MuseSoundsAudioProcessor * processor = dynamic_cast<MuseSoundsAudioProcessor *>(createPluginFilter());
        processor->prepareToPlay(22050, 64);
        processor->prepareToPlay(96000, 137);
        processor->prepareToPlay(48000, 4096);
        processor->prepareToPlay(192000, 4096);
        processor->prepareToPlay(11025, 4096);
        processor->prepareToPlay(44100, 512);
        delete processor;
    }
    
    void testCanProcessEventWithNoEvents() {
        MidiBuffer midiBuffer;
        AudioBuffer<float> audioBuffer;
        MuseSoundsAudioProcessor processor(createMockLib());
        processor.processBlock(audioBuffer, midiBuffer);
    }
    
    void testCanProcessEventWithOneEvent() {
        uint8 velo = 17;
        juce::MidiMessage noteOnMessage = MidiMessage::noteOn (1, 5, velo);
        MidiBuffer midiBuffer;
 
        noteOnMessage.setTimeStamp(1.0);
        midiBuffer.addEvent(noteOnMessage, 1);
        
        AudioBuffer<float> audioBuffer;
        MuseSoundsAudioProcessor processor(createMockLib());
        processor.processBlock(audioBuffer, midiBuffer);
    }
    
    void testCanProcessEventWithTwoEvents() {
        uint8 velo = 17;
        MidiBuffer midiBuffer;
        juce::MidiMessage noteOnMessage = MidiMessage::noteOn (1, 5, velo);
        noteOnMessage.setTimeStamp(1.0);
        midiBuffer.addEvent(noteOnMessage, 1.0);

        juce::MidiMessage noteOffMessage = MidiMessage::noteOn (1, 3, velo);
        noteOffMessage.setTimeStamp(2.0);
        midiBuffer.addEvent(noteOffMessage, 2);

        
        AudioBuffer<float> audioBuffer;
        MuseSoundsAudioProcessor processor(createMockLib());
        processor.processBlock(audioBuffer, midiBuffer);
    }
    
    void testCanProcessEventWithThreeEvents() {
        uint8 velo = 17;
        MidiBuffer midiBuffer;
        
        juce::MidiMessage noteOnMessage = MidiMessage::noteOn (1, 5, velo);
        noteOnMessage.setTimeStamp(1.0);
        midiBuffer.addEvent(noteOnMessage, 1);

        
        juce::MidiMessage noteOffMessage = MidiMessage::noteOn (1, 3, velo);
        noteOffMessage.setTimeStamp(2.0);
        midiBuffer.addEvent(noteOffMessage, 2);
        
        juce::MidiMessage noteOffMessage2 = MidiMessage::noteOn (3, 3, velo);
        noteOffMessage2.setTimeStamp(3.0);
        midiBuffer.addEvent(noteOffMessage, 3);

        AudioBuffer<float> audioBuffer;
        MuseSoundsAudioProcessor processor(createMockLib());
        processor.processBlock(audioBuffer, midiBuffer);
    }
};
 
// Creating a static instance will automatically add the instance to the array
// returned by UnitTest::getAllTests(), so the test will be included when you call
// UnitTestRunner::runAllTests()

//static MuseSoundsAudioProcessorTest test;
