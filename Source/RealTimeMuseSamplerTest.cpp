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
        int midiChannel = 1;
        AudioPlayHead* head = nullptr;
        //1 channel, 256 samples
        int audioBufferSize = 256;
        AudioBuffer<float> outputAudio(1, audioBufferSize);
        outputAudio.clear();
        MidiBuffer midiEvents;
        addNoteOn(midiEvents, 0, midiChannel, Note::A0);
        data.sampler->renderNextBlock(head, outputAudio, midiEvents, 0, audioBufferSize);
        
        //ensure that nothing was written to buffer
        assertSamplesEquals(outputAudio, 0, audioBufferSize, (float)Note::A0);
        
        midiEvents.clear();
        outputAudio.clear();
        
        data.sampler->renderNextBlock(head, outputAudio, midiEvents, 0, audioBufferSize);
        
        //ensure that nothing was written to buffer
        assertSamplesEquals(outputAudio, 0, audioBufferSize, (float)Note::A0);
    }
    
    void assertSamplesEquals(AudioBuffer<float> &outputAudio, int startSampleIncl, int endSampleExcl, float expected) {
        for(int i = startSampleIncl; i < endSampleExcl; i++) {
            assertApproximatelyEqual(outputAudio.getSample(0,i), expected);
        }
    }
    
    void addNoteOn(MidiBuffer &buffer, int sampleNumber, int channel, Note note) {
        uint8 velo = 55;
        MidiMessage noteOn = MidiMessage::noteOn(channel, note, velo);
        noteOn.setTimeStamp(sampleNumber);
        buffer.addEvent(noteOn, sampleNumber);
    }
    
    void addNoteOff(MidiBuffer &buffer, int sampleNumber, int channel, Note note) {
        uint8 velo = 55;
        MidiMessage noteOn = MidiMessage::noteOff(channel, note, velo);
        noteOn.setTimeStamp(sampleNumber);
        buffer.addEvent(noteOn, sampleNumber);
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
