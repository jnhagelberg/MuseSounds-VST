//
//  MuseSoundsEventGeneratorTest.cpp
//  UnitTestRunner
//
//  Created by Jeff Hagelberg on 1/6/24.
//

#include <JuceHeader.h>
#include "TestUtils.h"
#include "../midi/MuseSoundsEventGenerator.h"
class MuseSoundsEventGeneratorTest  : public juce::UnitTest
{
public:
    MuseSoundsEventGeneratorTest()  : juce::UnitTest ("Tests for MuseSoundsEventGenerator") {}
 
    void runTest() override
    {
        this->beginTest ("testCanProcessEvent");
        testCanProcessEvent();

        this->beginTest ("testNoteOnWithZeroVelocity");
        testNoteOnWithZeroVelocity();
        
    }
    
    //should be trated as note off
    void testNoteOnWithZeroVelocity() {
        
    }
    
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
    
    MessageInfo noteOff(uint64_t timstamp, int channel, Note note, uint8 velo) {
        MessageInfo result;
        MidiMessage toCopy = MidiMessage::noteOff (channel, note, velo);
        std::shared_ptr<juce::MidiMessage> noteOnMessage = std::make_shared<juce::MidiMessage>(toCopy);
        result.message = noteOnMessage;
        int rawDataSize = noteOnMessage->getRawDataSize();
        noteOnMessage->setTimeStamp(timstamp);
        result.metadata = MidiMessageMetadata(noteOnMessage->getRawData(), rawDataSize, timstamp);
        return result;
    }

    
    
    void testCanProcessEvent() {
        std::shared_ptr<MuseSoundsEventBuffer> buffer = std::make_shared<MuseSoundsEventBuffer>();
        uint8 velo = 32;
        
        MessageInfo noteOnMessage = noteOn(1, 1, Note::A0, velo);
        MuseSoundsEventGenerator generator(buffer);
        generator.processMidiMessage(0, noteOnMessage.metadata);
        expectEquals(generator.getTotalIncompleteEvents(), 1);
        expectEquals(buffer->size(), 0);
        
        MessageInfo noteOffMessage = noteOff(0, 1, Note::A0, velo);
        generator.processMidiMessage(1000, noteOffMessage.metadata);
        expectEquals(generator.getTotalIncompleteEvents(), 0);
        expectEquals(buffer->size(), 1);
        
        //validate event
        auto it = buffer->getEvents(1, 2);
        MidiEventPtr ptr = it.getAndRemoveNext();
        expectEquals(1, ptr->channel);
        expect(!ptr->newTempo.has_value());
        expect(!ptr->newTimeSignature.has_value());
        expect(ptr->noteInfo.has_value());
        expectEquals(static_cast<int>(Note::A0), ptr->noteInfo->noteNumber);
        expectEquals(999, ptr->noteInfo->lengthInSamples);
        expectEquals(velo, ptr->noteInfo->velocity);
        
        expect(! it.hasNext());
    }
};
 
// Creating a static instance will automatically add the instance to the array
// returned by UnitTest::getAllTests(), so the test will be included when you call
// UnitTestRunner::runAllTests()
static MuseSoundsEventGeneratorTest test;

