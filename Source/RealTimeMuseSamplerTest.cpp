//
//  RealTimeMuseSamplerTest.h
//  MUSE_SOUNDS_EXPLORER
//
//  Created by Jeff Hagelberg on 1/11/24.
//

#ifndef RealTimeMuseSamplerTest_h
#define RealTimeMuseSamplerTest_h

#include "RealTimeMuseSampler.h"
#include "MockSamplerLib.h"
#include "TestUtils.h"

//may use MuseSoundsEventGeneratorTest helper functions
class RealTimeMuseSamplerTest  : public juce::UnitTest
{
public:
    RealTimeMuseSamplerTest()  : juce::UnitTest ("Tests for RealTimeMuseSampler") {}
 
    void runTest() override {
        this->beginTest("testRenderEmptyMidiBuffer");
        testRenderEmptyMidiBuffer();
        
        this->beginTest("testRenderEmptyMidiBufferWhenNotesOn");
        testRenderEmptyMidiBufferWhenNotesOn();
        
        this->beginTest("testRenderTwoEventsWithSameTimeStampAtBeginningOfBuffer");
        
        //two events with same timestamp
        testRenderTwoEventsWithSameTimeStampAtBeginningOfBuffer();
        
        //3 events with same timestamp
        this->beginTest("testRenderThreeEventsWithSameTimeStampAtBeginningOfBuffer");
        testRenderThreeEventsWithSameTimeStampAtBeginningOfBuffer();

        this->beginTest("testRenderTwoEventsWithSameTimeStampAtInMiddleOfBuffer");
        testRenderTwoEventsWithSameTimeStampAtInMiddleOfBuffer();
        
        this->beginTest("testFirstEventIsAtSampleOne");
        //first event is at sample number 1
        testFirstEventIsAtSampleOne();
        
        //there is some event at sample number (bufferSize - 1) (the last possible sample number)
        this->beginTest("testEventIsAtLastPossibleSsmpleNumber");
        testEventIsAtLastPossibleSsmpleNumber();
       
        this->beginTest("Scenario 1");
        testScenarioOne();
        
        this->beginTest("Scenario 2");
        testScenarioTwo();
        
        this->beginTest("Scenario 3");
        testScenarioThree();

        
        this->beginTest("Scenario 4");
        testScenarioFour();
        
        this->beginTest("textOverlappingNotes");
        testOverlappingNotes();
        
        this->beginTest("testSameNoteWithDifferentLengths");
        testSameNoteWithDifferentLengths();
        
        this->beginTest("testSameNoteWithDifferentLengthsWithSustain");
        testSameNoteWithDifferentLengthsWithSustain();
        
        this->beginTest("testSustainEndsWhileNoteOn");
        testSustainEndsWhileNoteOn();
    }
    
    struct SamplerTestData {
        std::shared_ptr<RealTimeMuseSampler> sampler;
        std::shared_ptr<MockSamplerLib> samplerLib;
    };
    
    SamplerTestData setupTestData() {
        SamplerTestData data;
        data.samplerLib = std::make_shared<MockSamplerLib>();
        data.sampler = std::make_shared<RealTimeMuseSampler>(data.samplerLib);
        data.sampler->setCurrentPlaybackSampleRate(1, 512, 44100);
        MuseSamplerInstrument inst = data.samplerLib->readInstrumentList().at(0);
        data.sampler->onInstrumentChanged(inst);
        return data;
    }
    
    void testRenderEmptyMidiBuffer() {
        SamplerTestData data = setupTestData();
        AudioPlayHead* head = nullptr;
        //1 channel, 256 samples
        int audioBufferSize = 256;
        AudioBuffer<float> outputAudio(1, audioBufferSize);
        outputAudio.clear();
        MidiBuffer midiEvents;
        data.sampler->renderNextBlock(head, outputAudio, midiEvents, 0, audioBufferSize);
        
        //ensure that nothing was written to buffer
        assertSamplesEquals(outputAudio, 0, audioBufferSize, 0.0);
     }
    
    void testRenderEmptyMidiBufferWhenNotesOn() {
        SamplerTestData data = setupTestData();
        AudioPlayHead* head = nullptr;
        //1 channel, 256 samples
        int audioBufferSize = 256;
        AudioBuffer<float> outputAudio(1, audioBufferSize);
        outputAudio.clear();
        MidiBuffer midiEvents;
        addNoteOn(midiEvents, 0, MidiChennel::ONE, Note::A0);
        data.sampler->renderNextBlock(head, outputAudio, midiEvents, 0, audioBufferSize);
        
        //ensure that note is rendered to the audio buffer.  
        assertSamplesEquals(outputAudio, 0, audioBufferSize, (float)Note::A0);
        this->expectEquals(data.samplerLib->getNumProcessCalls(), 1);
        this->expectEquals(data.samplerLib->getNumNoteOnCalls(), 1);
        this->expectEquals(data.samplerLib->getNumNoteOffCalls(), 0);

        midiEvents.clear();
        outputAudio.clear();
        data.samplerLib->clearStats();
        
        data.sampler->renderNextBlock(head, outputAudio, midiEvents, 0, audioBufferSize);
        
        //note should still be playing
        assertSamplesEquals(outputAudio, 0, audioBufferSize, (float)Note::A0);
        this->expectEquals(data.samplerLib->getNumProcessCalls(), 1);
        this->expectEquals(data.samplerLib->getNumNoteOnCalls(), 0);
        this->expectEquals(data.samplerLib->getNumNoteOffCalls(), 0);
    }
    
    void testRenderTwoEventsWithSameTimeStampAtBeginningOfBuffer() {
        SamplerTestData data = setupTestData();
        AudioPlayHead* head = nullptr;
        //1 channel, 256 samples
        int audioBufferSize = 256;
        AudioBuffer<float> outputAudio(1, audioBufferSize);
        outputAudio.clear();
        MidiBuffer midiEvents;
        addNoteOn(midiEvents, 0, MidiChennel::ONE, Note::A0);
        addNoteOn(midiEvents, 0, MidiChennel::ONE, Note::B_FLAT_0);
        data.sampler->renderNextBlock(head, outputAudio, midiEvents, 0, audioBufferSize);
        
        //ensure that note is rendered to the audio buffer.
        assertSamplesEquals(outputAudio, 0, audioBufferSize, (float)(Note::A0 + Note::B_FLAT_0));
        this->expectEquals(data.samplerLib->getNumProcessCalls(), 1);
        this->expectEquals(data.samplerLib->getNumNoteOnCalls(), 2);
        this->expectEquals(data.samplerLib->getNumNoteOffCalls(), 0);

    }
    
    void testRenderThreeEventsWithSameTimeStampAtBeginningOfBuffer() {
        SamplerTestData data = setupTestData();
        AudioPlayHead* head = nullptr;
        //1 channel, 256 samples
        int audioBufferSize = 256;
        AudioBuffer<float> outputAudio(1, audioBufferSize);
        outputAudio.clear();
        MidiBuffer midiEvents;
        
        addNoteOn(midiEvents, 0, MidiChennel::ONE, Note::A0);
        addNoteOn(midiEvents, 0, MidiChennel::ONE, Note::B_FLAT_0);
        addNoteOn(midiEvents, 0, MidiChennel::ONE, Note::C1);
        
        data.sampler->renderNextBlock(head, outputAudio, midiEvents, 0, audioBufferSize);
        
        //ensure that note is rendered to the audio buffer.
        assertSamplesEquals(outputAudio, 0, audioBufferSize, (float)(Note::A0 + Note::B_FLAT_0 + Note::C1));
        this->expectEquals(data.samplerLib->getNumProcessCalls(), 1);
        this->expectEquals(data.samplerLib->getNumNoteOnCalls(), 3);
        this->expectEquals(data.samplerLib->getNumNoteOffCalls(), 0);
    }
    
    void testRenderTwoEventsWithSameTimeStampAtInMiddleOfBuffer() {
        SamplerTestData data = setupTestData();
        AudioPlayHead* head = nullptr;
        //1 channel, 256 samples
        int audioBufferSize = 256;
        AudioBuffer<float> outputAudio(1, audioBufferSize);
        outputAudio.clear();
        MidiBuffer midiEvents;
        addNoteOn(midiEvents, 128, MidiChennel::ONE, Note::A0);
        addNoteOn(midiEvents, 128, MidiChennel::ONE, Note::B_FLAT_0);
        data.sampler->renderNextBlock(head, outputAudio, midiEvents, 0, audioBufferSize);
        
        //ensure that note is rendered to the audio buffer.
        assertSamplesEquals(outputAudio, 0, 128, 0);
        assertSamplesEquals(outputAudio, 128, audioBufferSize, (float)(Note::A0 + Note::B_FLAT_0));
        this->expectEquals(data.samplerLib->getNumProcessCalls(), 2);
        this->expectEquals(data.samplerLib->getNumNoteOnCalls(), 2);
        this->expectEquals(data.samplerLib->getNumNoteOffCalls(), 0);
    }
    
    void testFirstEventIsAtSampleOne() {
        SamplerTestData data = setupTestData();
        AudioPlayHead* head = nullptr;
        //1 channel, 256 samples
        int audioBufferSize = 256;
        AudioBuffer<float> outputAudio(1, audioBufferSize);
        outputAudio.clear();
        MidiBuffer midiEvents;
        addNoteOn(midiEvents, 1, MidiChennel::ONE, Note::A0);
        data.sampler->renderNextBlock(head, outputAudio, midiEvents, 0, audioBufferSize);
        
        //ensure that note is rendered to the audio buffer.
        assertSamplesEquals(outputAudio, 0, 1, 0);
        assertSamplesEquals(outputAudio, 1, audioBufferSize, (float)(Note::A0));
        this->expectEquals(data.samplerLib->getNumProcessCalls(), 2);
        this->expectEquals(data.samplerLib->getNumNoteOnCalls(), 1);
        this->expectEquals(data.samplerLib->getNumNoteOffCalls(), 0);
    }
    
    void testEventIsAtLastPossibleSsmpleNumber() {
        SamplerTestData data = setupTestData();
        AudioPlayHead* head = nullptr;
        //1 channel, 256 samples
        int audioBufferSize = 256;
        AudioBuffer<float> outputAudio(1, audioBufferSize);
        outputAudio.clear();
        MidiBuffer midiEvents;
        addNoteOn(midiEvents, 255, MidiChennel::ONE, Note::A0);
        data.sampler->renderNextBlock(head, outputAudio, midiEvents, 0, audioBufferSize);
        
        //ensure that note is rendered to the audio buffer.
        assertSamplesEquals(outputAudio, 0, 255, 0);
        assertSamplesEquals(outputAudio, 255, audioBufferSize, (float)(Note::A0));
        this->expectEquals(data.samplerLib->getNumProcessCalls(), 2);
        this->expectEquals(data.samplerLib->getNumNoteOnCalls(), 1);
        this->expectEquals(data.samplerLib->getNumNoteOffCalls(), 0);
    }
    
    void testScenarioOne() {
        //t=0: e1, e2, e3.  t=5: e4, e5, e6.  t=10: e7, e8, e9.  Buffer: [0, 15)
        SamplerTestData data = setupTestData();
        AudioPlayHead* head = nullptr;
        //1 channel, 256 samples
        int audioBufferSize = 16;
        AudioBuffer<float> outputAudio(1, audioBufferSize);
        outputAudio.clear();
        MidiBuffer midiEvents;
        addNoteOn(midiEvents, 0, MidiChennel::ONE, Note::A0);
        addNoteOn(midiEvents, 0, MidiChennel::ONE, Note::B0);
        addNoteOn(midiEvents, 0, MidiChennel::ONE, Note::C1);
        addNoteOn(midiEvents, 5, MidiChennel::ONE, Note::D1);
        addNoteOn(midiEvents, 5, MidiChennel::ONE, Note::E1);
        addNoteOn(midiEvents, 5, MidiChennel::ONE, Note::F1);
        addNoteOn(midiEvents, 10, MidiChennel::ONE, Note::G1);
        addNoteOn(midiEvents, 10, MidiChennel::ONE, Note::A1);
        addNoteOn(midiEvents, 10, MidiChennel::ONE, Note::B1);
        data.sampler->renderNextBlock(head, outputAudio, midiEvents, 0, audioBufferSize);
        
        //ensure that note is rendered to the audio buffer.
        assertSamplesEquals(outputAudio, 0, 5, (float)(Note::A0 + Note::B0 + Note::C1));
        assertSamplesEquals(outputAudio, 5, 10, (float)(Note::A0 + Note::B0 + Note::C1 + Note::D1 + Note::E1 + Note::F1));
        assertSamplesEquals(outputAudio, 10, audioBufferSize, (float)(Note::A0 + Note::B0 + Note::C1 + Note::D1 + Note::E1 + Note::F1 + Note::G1 + Note::A1 + Note::B1));
        this->expectEquals(data.samplerLib->getNumProcessCalls(), 3);
        this->expectEquals(data.samplerLib->getNumNoteOnCalls(), 9);
        this->expectEquals(data.samplerLib->getNumNoteOffCalls(), 0);
    }
    
    
    void testScenarioTwo() {
        //t=1: e1, e2, e3.  t=5: e4, e5, e6.  t=10: e7, e8, e9.  Buffer: [0, 15)
        SamplerTestData data = setupTestData();
        AudioPlayHead* head = nullptr;
        //1 channel, 256 samples
        int audioBufferSize = 16;
        AudioBuffer<float> outputAudio(1, audioBufferSize);
        outputAudio.clear();
        MidiBuffer midiEvents;
        addNoteOn(midiEvents, 1, MidiChennel::ONE, Note::A0);
        addNoteOn(midiEvents, 1, MidiChennel::ONE, Note::B0);
        addNoteOn(midiEvents, 1, MidiChennel::ONE, Note::C1);
        addNoteOn(midiEvents, 5, MidiChennel::ONE, Note::D1);
        addNoteOn(midiEvents, 5, MidiChennel::ONE, Note::E1);
        addNoteOn(midiEvents, 5, MidiChennel::ONE, Note::F1);
        addNoteOn(midiEvents, 10, MidiChennel::ONE, Note::G1);
        addNoteOn(midiEvents, 10, MidiChennel::ONE, Note::A1);
        addNoteOn(midiEvents, 10, MidiChennel::ONE, Note::B1);
        data.sampler->renderNextBlock(head, outputAudio, midiEvents, 0, audioBufferSize);
        
        //ensure that note is rendered to the audio buffer.
        assertSamplesEquals(outputAudio, 0, 1, 0);
        assertSamplesEquals(outputAudio, 1, 5, (float)(Note::A0 + Note::B0 + Note::C1));
        assertSamplesEquals(outputAudio, 5, 10, (float)(Note::A0 + Note::B0 + Note::C1 + Note::D1 + Note::E1 + Note::F1));
        assertSamplesEquals(outputAudio, 10, audioBufferSize, (float)(Note::A0 + Note::B0 + Note::C1 + Note::D1 + Note::E1 + Note::F1 + Note::G1 + Note::A1 + Note::B1));
        this->expectEquals(data.samplerLib->getNumProcessCalls(), 4);
        this->expectEquals(data.samplerLib->getNumNoteOnCalls(), 9);
        this->expectEquals(data.samplerLib->getNumNoteOffCalls(), 0);
    }
    
    void testScenarioThree() {
        //t=0: e1. t=5:e2.  t=10: e3.  Render [0, 15)
        SamplerTestData data = setupTestData();
        AudioPlayHead* head = nullptr;
        //1 channel, 256 samples
        int audioBufferSize = 16;
        AudioBuffer<float> outputAudio(1, audioBufferSize);
        outputAudio.clear();
        MidiBuffer midiEvents;
        addNoteOn(midiEvents, 0, MidiChennel::ONE, Note::A0);
        addNoteOn(midiEvents, 5, MidiChennel::ONE, Note::D1);
        addNoteOn(midiEvents, 10, MidiChennel::ONE, Note::G1);
        data.sampler->renderNextBlock(head, outputAudio, midiEvents, 0, audioBufferSize);
        
        //ensure that note is rendered to the audio buffer.
        assertSamplesEquals(outputAudio, 0, 5, (float)(Note::A0));
        assertSamplesEquals(outputAudio, 5, 10, (float)(Note::A0 + Note::D1));
        assertSamplesEquals(outputAudio, 10, audioBufferSize, (float)(Note::A0 + Note::D1 +  Note::G1));
        this->expectEquals(data.samplerLib->getNumProcessCalls(), 3);
        this->expectEquals(data.samplerLib->getNumNoteOnCalls(), 3);
        this->expectEquals(data.samplerLib->getNumNoteOffCalls(), 0);
    }

    void testScenarioFour() {
        //t=1: e3.  t=5: 32.  t=10: e3.  Render [0, 15)
        SamplerTestData data = setupTestData();
        AudioPlayHead* head = nullptr;
        //1 channel, 256 samples
        int audioBufferSize = 16;
        AudioBuffer<float> outputAudio(1, audioBufferSize);
        outputAudio.clear();
        MidiBuffer midiEvents;
        addNoteOn(midiEvents, 1, MidiChennel::ONE, Note::A0);
        addNoteOn(midiEvents, 5, MidiChennel::ONE, Note::D1);
        addNoteOn(midiEvents, 10, MidiChennel::ONE, Note::G1);
        data.sampler->renderNextBlock(head, outputAudio, midiEvents, 0, audioBufferSize);
        
        //ensure that note is rendered to the audio buffer.
        assertSamplesEquals(outputAudio, 0, 1, 0);
        assertSamplesEquals(outputAudio, 1, 5, (float)(Note::A0));
        assertSamplesEquals(outputAudio, 5, 10, (float)(Note::A0 + Note::D1));
        assertSamplesEquals(outputAudio, 10, audioBufferSize, (float)(Note::A0 + Note::D1 +  Note::G1));
        this->expectEquals(data.samplerLib->getNumProcessCalls(), 4);
        this->expectEquals(data.samplerLib->getNumNoteOnCalls(), 3);
        this->expectEquals(data.samplerLib->getNumNoteOffCalls(), 0);
    }
    
    void testOverlappingNotes() {
        //overlapping notes example : A0, ON, D1 ON, D1 OFF, A0 OFF
        SamplerTestData data = setupTestData();
        AudioPlayHead* head = nullptr;
        //1 channel, 256 samples
        int audioBufferSize = 16;
        AudioBuffer<float> outputAudio(1, audioBufferSize);
        outputAudio.clear();
        MidiBuffer midiEvents;
        addNoteOn(midiEvents, 1, MidiChennel::ONE, Note::A0);
        addNoteOn(midiEvents, 5, MidiChennel::ONE, Note::D1);
        addNoteOff(midiEvents, 10, MidiChennel::ONE, Note::D1);
        addNoteOff(midiEvents, 13, MidiChennel::ONE, Note::A0);

        data.sampler->renderNextBlock(head, outputAudio, midiEvents, 0, audioBufferSize);
        
        //ensure that note is rendered to the audio buffer.
        assertSamplesEquals(outputAudio, 0, 1, 0);
        assertSamplesEquals(outputAudio, 1, 5, (float)(Note::A0));
        assertSamplesEquals(outputAudio, 5, 10, (float)(Note::A0 + Note::D1));
        assertSamplesEquals(outputAudio, 10, 13, (float)(Note::A0));
        assertSamplesEquals(outputAudio, 13, audioBufferSize, 0);

        this->expectEquals(data.samplerLib->getNumProcessCalls(), 5);
        this->expectEquals(data.samplerLib->getNumNoteOnCalls(), 2);
        this->expectEquals(data.samplerLib->getNumNoteOffCalls(), 2);
    }
    
    void testSameNoteWithDifferentLengths() {
        SamplerTestData data = setupTestData();
        AudioPlayHead* head = nullptr;
        //1 channel, 256 samples
        int audioBufferSize = 16;
        AudioBuffer<float> outputAudio(1, audioBufferSize);
        outputAudio.clear();
        MidiBuffer midiEvents;
        addNoteOn(midiEvents, 1, MidiChennel::ONE, Note::A0);
        addNoteOn(midiEvents, 1, MidiChennel::ONE, Note::A0);
        addNoteOn(midiEvents, 1, MidiChennel::ONE, Note::A0);
        addNoteOff(midiEvents, 5, MidiChennel::ONE, Note::A0);
        addNoteOff(midiEvents, 7, MidiChennel::ONE, Note::A0);
        addNoteOff(midiEvents, 10, MidiChennel::ONE, Note::A0);

        data.sampler->renderNextBlock(head, outputAudio, midiEvents, 0, audioBufferSize);
        
        //ensure that note is rendered to the audio buffer.
        assertSamplesEquals(outputAudio, 0, 1, 0);
        assertSamplesEquals(outputAudio, 1, 10, (float)(Note::A0));
        assertSamplesEquals(outputAudio, 10, audioBufferSize, 0);

        this->expectEquals(data.samplerLib->getNumProcessCalls(), 5);
        this->expectEquals(data.samplerLib->getNumNoteOnCalls(), 3);
        this->expectEquals(data.samplerLib->getNumNoteOffCalls(), 1);
    }
    
    void testSameNoteWithDifferentLengthsWithSustain() {
        SamplerTestData data = setupTestData();
        AudioPlayHead* head = nullptr;
        //1 channel, 256 samples
        int audioBufferSize = 16;
        AudioBuffer<float> outputAudio(1, audioBufferSize);
        outputAudio.clear();
        MidiBuffer midiEvents;
        addSustainOn(midiEvents, 1, MidiChennel::ONE);
        addNoteOn(midiEvents, 1, MidiChennel::ONE, Note::A0);
        addNoteOn(midiEvents, 1, MidiChennel::ONE, Note::A0);
        addNoteOn(midiEvents, 1, MidiChennel::ONE, Note::A0);
        addNoteOff(midiEvents, 5, MidiChennel::ONE, Note::A0);
        addNoteOff(midiEvents, 7, MidiChennel::ONE, Note::A0);
        addNoteOff(midiEvents, 10, MidiChennel::ONE, Note::A0);
        addSustainOff(midiEvents, 12, MidiChennel::ONE);

        
        data.sampler->renderNextBlock(head, outputAudio, midiEvents, 0, audioBufferSize);
        
        //ensure that note is rendered to the audio buffer.
        assertSamplesEquals(outputAudio, 0, 1, 0);
        assertSamplesEquals(outputAudio, 1, 12, (float)(Note::A0));
        assertSamplesEquals(outputAudio, 12, audioBufferSize, 0);

        this->expectEquals(data.samplerLib->getNumProcessCalls(), 6);
        this->expectEquals(data.samplerLib->getNumNoteOnCalls(), 3);
        this->expectEquals(data.samplerLib->getNumNoteOffCalls(), 1);
    }
    
    void testSustainEndsWhileNoteOn() {
        SamplerTestData data = setupTestData();
        AudioPlayHead* head = nullptr;
        //1 channel, 256 samples
        int audioBufferSize = 16;
        AudioBuffer<float> outputAudio(1, audioBufferSize);
        outputAudio.clear();
        MidiBuffer midiEvents;
        addSustainOn(midiEvents, 1, MidiChennel::ONE);
        addNoteOn(midiEvents, 1, MidiChennel::ONE, Note::A0);
        addSustainOff(midiEvents, 5, MidiChennel::ONE);
        addNoteOff(midiEvents, 7, MidiChennel::ONE, Note::A0);

        data.sampler->renderNextBlock(head, outputAudio, midiEvents, 0, audioBufferSize);
        
        //ensure that note is rendered to the audio buffer.
        assertSamplesEquals(outputAudio, 0, 1, 0);
        assertSamplesEquals(outputAudio, 1, 7, (float)(Note::A0));
        assertSamplesEquals(outputAudio, 7, audioBufferSize, 0);

        this->expectEquals(data.samplerLib->getNumProcessCalls(), 4);
        this->expectEquals(data.samplerLib->getNumNoteOnCalls(), 1);
        this->expectEquals(data.samplerLib->getNumNoteOffCalls(), 1);
        
    }
    
    void assertSamplesEquals(AudioBuffer<float> &outputAudio, int startSampleIncl, int endSampleExcl, float expected) {
        for(int i = startSampleIncl; i < endSampleExcl; i++) {
            assertApproximatelyEqual(outputAudio.getSample(0,i), expected);
        }
    }
    
    void addNoteOn(MidiBuffer &buffer, int sampleNumber, MidiChennel channel, Note note) {
        uint8 velo = 55;
        MidiMessage noteOn = MidiMessage::noteOn(channel, note, velo);
        noteOn.setTimeStamp(sampleNumber);
        buffer.addEvent(noteOn, sampleNumber);
    }
    
    void addNoteOff(MidiBuffer &buffer, int sampleNumber, MidiChennel channel, Note note) {
        uint8 velo = 55;
        MidiMessage noteOff = MidiMessage::noteOff(channel, note, velo);
        noteOff.setTimeStamp(sampleNumber);
        buffer.addEvent(noteOff, sampleNumber);
    }
    int SUSTAIN_PEDAL_CONTROLLER = 0x40;
    
    void addSustainOn(MidiBuffer &buffer, int sampleNumber, MidiChennel channel) {
        MidiMessage pedalOn = MidiMessage::controllerEvent(channel, SUSTAIN_PEDAL_CONTROLLER, 127);
        pedalOn.setTimeStamp(sampleNumber);
        buffer.addEvent(pedalOn, sampleNumber);
    }

    void addSustainOff(MidiBuffer &buffer, int sampleNumber, MidiChennel channel) {
        MidiMessage pedalOff = MidiMessage::controllerEvent(channel, SUSTAIN_PEDAL_CONTROLLER, 0);
        pedalOff.setTimeStamp(sampleNumber);
        buffer.addEvent(pedalOff, sampleNumber);
    }
    
    void assertApproximatelyEqual(float actual, float found) {
        this->expectWithinAbsoluteError(actual, found, 0.0000001f);
    
    }

    
    
  
};
 
// Creating a static instance will automatically add the instance to the array
// returned by UnitTest::getAllTests(), so the test will be included when you call
// UnitTestRunner::runAllTests()
static RealTimeMuseSamplerTest test;

#endif /* RealTimeMuseSamplerTest_h */
