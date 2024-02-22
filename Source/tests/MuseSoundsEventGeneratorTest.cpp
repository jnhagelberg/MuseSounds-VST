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

        this->beginTest ("testProcessTwoEventsWithSameStartAndEndTimestamps");
        testProcessTwoEventsWithSameStartAndEndTimestamps();
        
        
        //above test with different start times, same end time

        testProcessTwoEventsWithDifferentStartAndSameEndTimestamps();
        testProcessTwoEventsWithSameStartAndDifferentEndTimestamps();

        //above test with different end times, different start times
        testProcessTwoEventsWithDifferentStartEndEndTimestamps();

        this->beginTest ("testNoteOnWithZeroVelocity");
        testNoteOnWithZeroVelocity();

        //TODO: tests with events in different channels
        testEventsInDifferentChannels();
        
        //TODO: tests with multiple notes in the same channel being resolved, note events interleaved
        //TODO: test with multiple notes in 2 or 3 channels, notes interleaved

        
    }
    
    //should be treated as note off
    void testNoteOnWithZeroVelocity() {
        std::shared_ptr<MuseSoundsEventBuffer> buffer = std::make_shared<MuseSoundsEventBuffer>();
        uint8 velo = 32;
        
        MessageInfo noteOnMessage = noteOn(1, 1, Note::A0, velo);
        MuseSoundsEventGenerator generator(buffer);
        generator.processMidiMessage(0, noteOnMessage.metadata);
        expectEquals(generator.getTotalIncompleteEvents(), 1);
        expectEquals(buffer->size(), 0);
        
        //note on with 0 velocity should be treated as note off
        MessageInfo noteOffMessage = noteOn(0, 1, Note::A0, 0);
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
    
    
    void testProcessTwoEventsWithSameStartAndEndTimestamps() {
        std::shared_ptr<MuseSoundsEventBuffer> buffer = std::make_shared<MuseSoundsEventBuffer>();
        uint8 velo = 32;
        
        MessageInfo noteOnMessage = noteOn(1, 1, Note::A0, velo);
        MuseSoundsEventGenerator generator(buffer);
        generator.processMidiMessage(0, noteOnMessage.metadata);
        expectEquals(generator.getTotalIncompleteEvents(), 1);
        expectEquals(buffer->size(), 0);
        
        MessageInfo noteOnMessage2 = noteOn(1, 1, Note::A0, velo);
        generator.processMidiMessage(0, noteOnMessage2.metadata);
        expectEquals(generator.getTotalIncompleteEvents(), 1);
        expectEquals(buffer->size(), 0);
        
        MessageInfo noteOffMessage = noteOff(0, 1, Note::A0, velo);
        generator.processMidiMessage(1000, noteOffMessage.metadata);
        expectEquals(generator.getTotalIncompleteEvents(), 1);
        expectEquals(buffer->size(), 0);
        
        MessageInfo noteOffMessage2 = noteOff(0, 1, Note::A0, velo);
        generator.processMidiMessage(1000, noteOffMessage2.metadata);
        expectEquals(generator.getTotalIncompleteEvents(), 0);
        expectEquals(buffer->size(), 1);
        
        
        //validate event -- only 1 event should be added to buffer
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
    
    void testProcessTwoEventsWithDifferentStartAndSameEndTimestamps() {
        std::shared_ptr<MuseSoundsEventBuffer> buffer = std::make_shared<MuseSoundsEventBuffer>();
 
        
        //test note1 start time > note 2 start time
        MessageInfo message1 = noteOn(1, 1, Note::A0, 32);
        MuseSoundsEventGenerator generator(buffer);
        generator.processMidiMessage(5, message1.metadata);
        expectEquals(generator.getTotalIncompleteEvents(), 1);
        expectEquals(buffer->size(), 0);
        
        MessageInfo message2 = noteOn(1, 1, Note::A0, 33);
        generator.processMidiMessage(0, message2.metadata);
        expectEquals(generator.getTotalIncompleteEvents(), 1);
        expectEquals(buffer->size(), 0);
        
        MessageInfo message3 = noteOff(0, 1, Note::A0, 34);
        generator.processMidiMessage(1000, message3.metadata);
        expectEquals(generator.getTotalIncompleteEvents(), 1);
        expectEquals(buffer->size(), 0);
        
        MessageInfo message4 = noteOff(0, 1, Note::A0, 35);
        generator.processMidiMessage(1000, message4.metadata);
        expectEquals(generator.getTotalIncompleteEvents(), 0);
        expectEquals(buffer->size(), 1);
        
    
        //test note 1 start time > note 2 start time
        
        MessageInfo message5 = noteOn(1, 1, Note::A0, 33);
        generator.processMidiMessage(1010, message5.metadata);
        expectEquals(generator.getTotalIncompleteEvents(), 1);
        expectEquals(buffer->size(), 1);
        
        MessageInfo message6 = noteOn(1, 1, Note::A0, 32);
        generator.processMidiMessage(1015, message6.metadata);
        expectEquals(generator.getTotalIncompleteEvents(), 1);
        expectEquals(buffer->size(), 1);
        
        
        MessageInfo message7 = noteOff(0, 1, Note::A0, 34);
        generator.processMidiMessage(101000, message7.metadata);
        expectEquals(generator.getTotalIncompleteEvents(), 1);
        expectEquals(buffer->size(), 1);
        
        MessageInfo message8 = noteOff(0, 1, Note::A0, 35);
        generator.processMidiMessage(101000, message8.metadata);
        expectEquals(generator.getTotalIncompleteEvents(), 0);
        expectEquals(buffer->size(), 2);


        //validate events
        auto it = buffer->getEvents(1, 200000);
        
        MidiEventPtr ptr = it.getAndRemoveNext();
        expectEquals(1, ptr->channel);
        expectEquals(static_cast<uint64_t>(1), ptr->positionInSamples);
        expect(!ptr->newTempo.has_value());
        expect(!ptr->newTimeSignature.has_value());
        expect(ptr->noteInfo.has_value());
        expectEquals(static_cast<int>(Note::A0), ptr->noteInfo->noteNumber);
        expectEquals(999, ptr->noteInfo->lengthInSamples);
        expectEquals(static_cast<uint8>(33), ptr->noteInfo->velocity);
        expect(it.hasNext());
        
        ptr = it.getAndRemoveNext();
        expectEquals(1, ptr->channel);
        expectEquals(static_cast<uint64_t>(1011), ptr->positionInSamples);
        expect(!ptr->newTempo.has_value());
        expect(!ptr->newTimeSignature.has_value());
        expect(ptr->noteInfo.has_value());
        expectEquals(static_cast<int>(Note::A0), ptr->noteInfo->noteNumber);
        expectEquals(99989, ptr->noteInfo->lengthInSamples);
        expectEquals(static_cast<uint8>(33), ptr->noteInfo->velocity);
        
        
        expect(! it.hasNext());
    }
    
    void testProcessTwoEventsWithSameStartAndDifferentEndTimestamps() {
        std::shared_ptr<MuseSoundsEventBuffer> buffer = std::make_shared<MuseSoundsEventBuffer>();
 
        
        //test note1 end time > note 2 end time
        MessageInfo message1 = noteOn(1, 1, Note::A0, 32);
        MuseSoundsEventGenerator generator(buffer);
        generator.processMidiMessage(0, message1.metadata);
        expectEquals(generator.getTotalIncompleteEvents(), 1);
        expectEquals(buffer->size(), 0);
        
        MessageInfo message2 = noteOn(1, 1, Note::A0, 33);
        generator.processMidiMessage(0, message2.metadata);
        expectEquals(generator.getTotalIncompleteEvents(), 1);
        expectEquals(buffer->size(), 0);
        
        MessageInfo message3 = noteOff(0, 1, Note::A0, 34);
        generator.processMidiMessage(1050, message3.metadata);
        expectEquals(generator.getTotalIncompleteEvents(), 1);
        expectEquals(buffer->size(), 0);
        
        MessageInfo message4 = noteOff(0, 1, Note::A0, 35);
        generator.processMidiMessage(1000, message4.metadata);
        expectEquals(generator.getTotalIncompleteEvents(), 0);
        expectEquals(buffer->size(), 1);
        
    
        //test note 1 end time  > note 2 end time
        
        MessageInfo message5 = noteOn(1, 1, Note::A0, 33);
        generator.processMidiMessage(1010, message5.metadata);
        expectEquals(generator.getTotalIncompleteEvents(), 1);
        expectEquals(buffer->size(), 1);
        
        MessageInfo message6 = noteOn(1, 1, Note::A0, 32);
        generator.processMidiMessage(1015, message6.metadata);
        expectEquals(generator.getTotalIncompleteEvents(), 1);
        expectEquals(buffer->size(), 1);
        
        
        MessageInfo message7 = noteOff(0, 1, Note::A0, 34);
        generator.processMidiMessage(101000, message7.metadata);
        expectEquals(generator.getTotalIncompleteEvents(), 1);
        expectEquals(buffer->size(), 1);
        
        MessageInfo message8 = noteOff(0, 1, Note::A0, 35);
        generator.processMidiMessage(101050, message8.metadata);
        expectEquals(generator.getTotalIncompleteEvents(), 0);
        expectEquals(buffer->size(), 2);


        //validate events
        auto it = buffer->getEvents(1, 200000);
        
        MidiEventPtr ptr = it.getAndRemoveNext();
        expectEquals(1, ptr->channel);
        expectEquals(static_cast<uint64_t>(1), ptr->positionInSamples);
        expect(!ptr->newTempo.has_value());
        expect(!ptr->newTimeSignature.has_value());
        expect(ptr->noteInfo.has_value());
        expectEquals(static_cast<int>(Note::A0), ptr->noteInfo->noteNumber);
        expectEquals(1049, ptr->noteInfo->lengthInSamples);
        expectEquals(static_cast<uint8>(32), ptr->noteInfo->velocity);
        expect(it.hasNext());
        
        ptr = it.getAndRemoveNext();
        expectEquals(1, ptr->channel);
        expectEquals(static_cast<uint64_t>(1011), ptr->positionInSamples);
        expect(!ptr->newTempo.has_value());
        expect(!ptr->newTimeSignature.has_value());
        expect(ptr->noteInfo.has_value());
        expectEquals(static_cast<int>(Note::A0), ptr->noteInfo->noteNumber);
        expectEquals(100039, ptr->noteInfo->lengthInSamples);
        expectEquals(static_cast<uint8>(33), ptr->noteInfo->velocity);
        
        
        expect(! it.hasNext());
    }
    
    
    void testProcessTwoEventsWithDifferentStartEndEndTimestamps() {
        std::shared_ptr<MuseSoundsEventBuffer> buffer = std::make_shared<MuseSoundsEventBuffer>();
 
        MuseSoundsEventGenerator generator(buffer);
        // note 1 start time > note 2 start time
        // note 1 end time > note 2 end time


        uint64_t tsIncrement = 0;
        int initialBufferSize = 0;
        {
            MessageInfo message1 = noteOn(1, 1, Note::A0, 32);
            generator.processMidiMessage(tsIncrement + 50, message1.metadata);
            expectEquals(generator.getTotalIncompleteEvents(), 1);
            expectEquals(buffer->size(), initialBufferSize);
            
            MessageInfo message2 = noteOn(1, 1, Note::A0, 33);
            generator.processMidiMessage(tsIncrement + 0, message2.metadata);
            expectEquals(generator.getTotalIncompleteEvents(), 1);
            expectEquals(buffer->size(), initialBufferSize);
            
            MessageInfo message3 = noteOff(0, 1, Note::A0, 34);
            generator.processMidiMessage(tsIncrement + 1050, message3.metadata);
            expectEquals(generator.getTotalIncompleteEvents(), 1);
            expectEquals(buffer->size(), initialBufferSize);
            
            MessageInfo message4 = noteOff(0, 1, Note::A0, 35);
            generator.processMidiMessage(tsIncrement + 1000, message4.metadata);
            expectEquals(generator.getTotalIncompleteEvents(), 0);
            expectEquals(buffer->size(), initialBufferSize + 1);
        }
        tsIncrement = 2000;
        initialBufferSize = 1;
        
        //note 1 start time < note 2 start time
        //note 1 end time > note 2 end time
        {
            
            MessageInfo message1 = noteOn(1, 1, Note::A0, 33);
            generator.processMidiMessage(tsIncrement + 0, message1.metadata);
            expectEquals(generator.getTotalIncompleteEvents(), 1);
            expectEquals(buffer->size(), initialBufferSize);
            
            MessageInfo message2 = noteOn(1, 1, Note::A0, 32);
            generator.processMidiMessage(tsIncrement + 50, message2.metadata);
            expectEquals(generator.getTotalIncompleteEvents(), 1);
            expectEquals(buffer->size(), initialBufferSize);
 
            
            MessageInfo message3 = noteOff(0, 1, Note::A0, 34);
            generator.processMidiMessage(tsIncrement + 1050, message3.metadata);
            expectEquals(generator.getTotalIncompleteEvents(), 1);
            expectEquals(buffer->size(), initialBufferSize);
            
            MessageInfo message4 = noteOff(0, 1, Note::A0, 35);
            generator.processMidiMessage(tsIncrement + 1000, message4.metadata);
            expectEquals(generator.getTotalIncompleteEvents(), 0);
            expectEquals(buffer->size(), initialBufferSize + 1);
        }
        tsIncrement = 4000;
        initialBufferSize = 2;
        
        
        //note 1 start time > note 2 start time
        //note 1 end time < note 2 end time
        {
            
            MessageInfo message1 = noteOn(1, 1, Note::A0, 32);
            generator.processMidiMessage(tsIncrement + 50, message1.metadata);
            expectEquals(generator.getTotalIncompleteEvents(), 1);
            expectEquals(buffer->size(), initialBufferSize);
            
            MessageInfo message2 = noteOn(1, 1, Note::A0, 33);
            generator.processMidiMessage(tsIncrement + 0, message2.metadata);
            expectEquals(generator.getTotalIncompleteEvents(), 1);
            expectEquals(buffer->size(), initialBufferSize);
            
            MessageInfo message3 = noteOff(0, 1, Note::A0, 35);
            generator.processMidiMessage(tsIncrement + 1000, message3.metadata);
            expectEquals(generator.getTotalIncompleteEvents(), 1);
            expectEquals(buffer->size(), initialBufferSize);
            
            MessageInfo message4 = noteOff(0, 1, Note::A0, 34);
            generator.processMidiMessage(tsIncrement + 1050, message4.metadata);
            expectEquals(generator.getTotalIncompleteEvents(), 0);
            expectEquals(buffer->size(), initialBufferSize + 1);
            
   
        }
        
        tsIncrement = 6000;
        initialBufferSize = 3;
        
        
        //note 1 start time < note 2 start time
        //note 1 end time < note 2 end time

        {
            
            MessageInfo message1 = noteOn(1, 1, Note::A0, 33);
            generator.processMidiMessage(tsIncrement + 0, message1.metadata);
            expectEquals(generator.getTotalIncompleteEvents(), 1);
            expectEquals(buffer->size(), initialBufferSize);
            
            MessageInfo message2 = noteOn(1, 1, Note::A0, 32);
            generator.processMidiMessage(tsIncrement + 50, message2.metadata);
            expectEquals(generator.getTotalIncompleteEvents(), 1);
            expectEquals(buffer->size(), initialBufferSize);
            
            MessageInfo message3 = noteOff(0, 1, Note::A0, 35);
            generator.processMidiMessage(tsIncrement + 1000, message3.metadata);
            expectEquals(generator.getTotalIncompleteEvents(), 1);
            expectEquals(buffer->size(), initialBufferSize);
            
            MessageInfo message4 = noteOff(0, 1, Note::A0, 34);
            generator.processMidiMessage(tsIncrement + 1050, message4.metadata);
            expectEquals(generator.getTotalIncompleteEvents(), 0);
            expectEquals(buffer->size(), initialBufferSize + 1);
        }


        //validate events
        auto it = buffer->getEvents(1, 2000000);
        uint64_t expectedStartTime = 1;
        MidiEventPtr ptr = it.getAndRemoveNext();
        expectEquals(1, ptr->channel);
        expectEquals(expectedStartTime, ptr->positionInSamples);
        expect(!ptr->newTempo.has_value());
        expect(!ptr->newTimeSignature.has_value());
        expect(ptr->noteInfo.has_value());
        expectEquals(static_cast<int>(Note::A0), ptr->noteInfo->noteNumber);
        expectEquals(1049, ptr->noteInfo->lengthInSamples);
        expectEquals(static_cast<uint8>(33), ptr->noteInfo->velocity);
        expect(it.hasNext());
        
        expectedStartTime = 2001;
        ptr = it.getAndRemoveNext();
        expectEquals(1, ptr->channel);
        expectEquals(expectedStartTime, ptr->positionInSamples);
        expect(!ptr->newTempo.has_value());
        expect(!ptr->newTimeSignature.has_value());
        expect(ptr->noteInfo.has_value());
        expectEquals(static_cast<int>(Note::A0), ptr->noteInfo->noteNumber);
        expectEquals(1049, ptr->noteInfo->lengthInSamples);
        expectEquals(static_cast<uint8>(33), ptr->noteInfo->velocity);
        expect(it.hasNext());
        expectedStartTime = 4001;
        
        ptr = it.getAndRemoveNext();
        expectEquals(1, ptr->channel);
        expectEquals(expectedStartTime, ptr->positionInSamples);
        expect(!ptr->newTempo.has_value());
        expect(!ptr->newTimeSignature.has_value());
        expect(ptr->noteInfo.has_value());
        expectEquals(static_cast<int>(Note::A0), ptr->noteInfo->noteNumber);
        expectEquals(1049, ptr->noteInfo->lengthInSamples);
        expectEquals(static_cast<uint8>(33), ptr->noteInfo->velocity);
        expect(it.hasNext());
        
        expectedStartTime = 6001;
        ptr = it.getAndRemoveNext();
        expectEquals(1, ptr->channel);
        expectEquals(expectedStartTime, ptr->positionInSamples);
        expect(!ptr->newTempo.has_value());
        expect(!ptr->newTimeSignature.has_value());
        expect(ptr->noteInfo.has_value());
        expectEquals(static_cast<int>(Note::A0), ptr->noteInfo->noteNumber);
        expectEquals(1049, ptr->noteInfo->lengthInSamples);
        expectEquals(static_cast<uint8>(33), ptr->noteInfo->velocity);

        expect(! it.hasNext());
    }
    
    
    void testEventsInDifferentChannels() {
        std::shared_ptr<MuseSoundsEventBuffer> buffer = std::make_shared<MuseSoundsEventBuffer>();
 
        MuseSoundsEventGenerator generator(buffer);
        // note 1 start time > note 2 start time
        // note 1 end time > note 2 end time

        int channel1 = 1;
        int channel2 = 2;
        uint64_t tsIncrement = 0;
        int initialBufferSize = 0;
        {
            MessageInfo message1 = noteOn(1, channel1, Note::A0, 32);
            generator.processMidiMessage(tsIncrement + 50, message1.metadata);
            expectEquals(generator.getTotalIncompleteEvents(), 1);
            expectEquals(buffer->size(), initialBufferSize);
            
            MessageInfo message2 = noteOn(1, channel2, Note::A0, 33);
            generator.processMidiMessage(tsIncrement + 0, message2.metadata);
            expectEquals(generator.getTotalIncompleteEvents(), 2);
            expectEquals(buffer->size(), initialBufferSize);
            
            MessageInfo message3 = noteOff(0, channel1, Note::A0, 34);
            generator.processMidiMessage(tsIncrement + 1050, message3.metadata);
            expectEquals(generator.getTotalIncompleteEvents(), 1);
            expectEquals(buffer->size(), initialBufferSize + 1);
            
            MessageInfo message4 = noteOff(0, channel2, Note::A0, 35);
            generator.processMidiMessage(tsIncrement + 1000, message4.metadata);
            expectEquals(generator.getTotalIncompleteEvents(), 0);
            expectEquals(buffer->size(), initialBufferSize + 2);
        }
        tsIncrement = 3000;
        initialBufferSize = 2;
        {
            MessageInfo message1 = noteOn(1, channel1, Note::A0, 32);
            generator.processMidiMessage(tsIncrement + 0, message1.metadata);
            expectEquals(generator.getTotalIncompleteEvents(), 1);
            expectEquals(buffer->size(), initialBufferSize);
            
            MessageInfo message2 = noteOn(1, channel2, Note::A0, 33);
            generator.processMidiMessage(tsIncrement + 0, message2.metadata);
            expectEquals(generator.getTotalIncompleteEvents(), 2);
            expectEquals(buffer->size(), initialBufferSize);
            
            MessageInfo message3 = noteOff(0, channel1, Note::A0, 34);
            generator.processMidiMessage(tsIncrement + 1000, message3.metadata);
            expectEquals(generator.getTotalIncompleteEvents(), 1);
            expectEquals(buffer->size(), initialBufferSize + 1);
            
            MessageInfo message4 = noteOff(0, channel2, Note::A0, 35);
            generator.processMidiMessage(tsIncrement + 1000, message4.metadata);
            expectEquals(generator.getTotalIncompleteEvents(), 0);
            expectEquals(buffer->size(), initialBufferSize + 2);
        }
        
        
        MuseSoundsEvent expected1;
        expected1.channel = channel2;
        expected1.noteInfo = NoteInfo();
        expected1.positionInSamples = 1;
        expected1.noteInfo->noteNumber = Note::A0;
        expected1.noteInfo->velocity = 33;
        expected1.noteInfo->lengthInSamples=999;
        
        MuseSoundsEvent expected2;
        expected2.channel = channel1;
        expected2.noteInfo = NoteInfo();
        expected2.positionInSamples = 51;
        expected2.noteInfo->noteNumber = Note::A0;
        expected2.noteInfo->velocity = 32;
        expected2.noteInfo->lengthInSamples = 999;

        MuseSoundsEvent expected3a;
        expected3a.channel = channel1;
        expected3a.noteInfo = NoteInfo();
        expected3a.positionInSamples = 3001;
        expected3a.noteInfo->noteNumber = Note::A0;
        expected3a.noteInfo->velocity = 32;
        expected3a.noteInfo->lengthInSamples = 999;
        

        MuseSoundsEvent expected3b;
        expected3b.channel = channel2;
        expected3b.noteInfo = NoteInfo();
        expected3b.positionInSamples = 3001;
        expected3b.noteInfo->noteNumber = Note::A0;
        expected3b.noteInfo->velocity = 33;
        expected3b.noteInfo->lengthInSamples = 999;
        
        
        //validate events
        auto it = buffer->getEvents(1, 2000000);
        uint64_t expectedStartTime = 1;
        MidiEventPtr ptr = it.getAndRemoveNext();
        expectEquals(*ptr, expected1);
        expect(it.hasNext());
        
        expectedStartTime = 2001;
        ptr = it.getAndRemoveNext();
        expectEquals(*ptr, expected2);
        expect(it.hasNext());
        
        expectedStartTime = 4001;
        //next event could be expected3a or expected3b.  Both have same
        //timestamp
        bool expected3aFound = false;
        bool expected3bFound = false;
        ptr = it.getAndRemoveNext();
        if(*ptr == expected3a) {
            expected3aFound = true;
        }
        if(*ptr == expected3b) {
            expected3bFound = true;
        }
        expect(expected3aFound || expected3bFound);
        
        expect(it.hasNext());
        ptr = it.getAndRemoveNext();
        if (! expected3aFound) {
            expectEquals(*ptr, expected3a);
        }
        else {
            expectEquals(*ptr, expected3b);
        }

        expect(! it.hasNext());
    }
};
 
// Creating a static instance will automatically add the instance to the array
// returned by UnitTest::getAllTests(), so the test will be included when you call
// UnitTestRunner::runAllTests()
static MuseSoundsEventGeneratorTest test;

