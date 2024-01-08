//
//  MuseSoundsEventGeneratorTest.cpp
//  UnitTestRunner
//
//  Created by Jeff Hagelberg on 1/6/24.
//

#include <JuceHeader.h>

#include "MuseSoundsEventGenerator.h"
class MuseSoundsEventGeneratorTest  : public juce::UnitTest
{
public:
    MuseSoundsEventGeneratorTest()  : juce::UnitTest ("Tests for MuseSoundsEventGenerator") {}
 
    void runTest() override
    {
        this->beginTest ("testCanProcessEvent");
        testProcessFromBeginning();

        this->beginTest ("testNoteOnWithZeroVelocity");
        testNoteOnWithZeroVelocity();
        
    }
    
    //should be trated as note off
    void testNoteOnWithZeroVelocity() {
        
    }
    
    enum Note : int {
        A0 = 21,
        B_FLAT = 22,
        B0 = 23,
        C1 = 24
    };
    
    struct MessageInfo {
        MidiMessageMetadata metadata;
        std::shared_ptr<juce::MidiMessage> message;
    };
    
    //return a struct since MidiMessageMetadata does not contain
    //any data.  If we don't return the message too, it will be deleted
    //when the method exists.  That will corrupt the metadata
    MessageInfo noteOn(uint64_t timstamp, int channel, Note note, uint8 velo) {
        MessageInfo result;
        MidiMessage toCopy = MidiMessage::noteOn (channel, note, velo);
        std::shared_ptr<juce::MidiMessage> noteOnMessage = std::make_shared<juce::MidiMessage>(toCopy);
        result.message = noteOnMessage;
        int rawDataSize = noteOnMessage->getRawDataSize();
        noteOnMessage->setTimeStamp(timstamp);
        result.metadata = MidiMessageMetadata(noteOnMessage->getRawData(), rawDataSize, timstamp);        
        return result;
    }

    
    
    void testProcessFromBeginning() {
        std::shared_ptr<MuseSoundsEventBuffer> buffer = std::make_shared<MuseSoundsEventBuffer>();
        uint8 velo = 32;
        
        MessageInfo noteOnMessage = noteOn(1, 1, Note::A0, velo);
        MuseSoundsEventGenerator generator(buffer);
        generator.processMidiMessage(0, noteOnMessage.metadata);
        expectEquals(generator.getTotalIncompleteEvents(), 1);
        expectEquals(buffer->size(), 0);
        
        //try adding same note a
        MessageInfo noteOnMessage2 = noteOn(1, 1, Note::A0, velo);
        generator.processMidiMessage(0, noteOnMessage2.metadata);
        //TODO: fix me
        //expectEquals(generator.getTotalIncompleteEvents(), 2);
        expectEquals(buffer->size(), 0);
        
    }
};
 
// Creating a static instance will automatically add the instance to the array
// returned by UnitTest::getAllTests(), so the test will be included when you call
// UnitTestRunner::runAllTests()
static MuseSoundsEventGeneratorTest test;

