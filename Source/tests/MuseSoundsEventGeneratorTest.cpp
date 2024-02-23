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
        this->beginTest("testProcessTwoEventsWithDifferentStartAndSameEndTimestamps");
        testProcessTwoEventsWithDifferentStartAndSameEndTimestamps();
        
        this->beginTest("testProcessTwoEventsWithSameStartAndDifferentEndTimestamps");
        testProcessTwoEventsWithSameStartAndDifferentEndTimestamps();

        //above test with different end times, different start times
        this->beginTest("testProcessTwoEventsWithDifferentStartEndEndTimestamps");
        testProcessTwoEventsWithDifferentStartEndEndTimestamps();

        this->beginTest ("testNoteOnWithZeroVelocity");
        testNoteOnWithZeroVelocity();

        this->beginTest("testEventsInDifferentChannels");
        testEventsInDifferentChannels();
        
        this->beginTest("testMultipleNotesInSameChannel");
        testMultipleNotesInSameChannel();
        
        this->beginTest("testProcessAllNotesOffEvent");
        testProcessAllNotesOffEvent();
        
        //TODO: test process all notes off event
        
        //TODO: test with multiple notes in 2 or 3 channels, notes interleaved

        //TODO: test finalize buffer at end with pending notes present
        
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
        expectEquals(999ull, ptr->noteInfo->lengthInSamples);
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
    MessageInfo noteOn(int timestamp, int channel, Note note, uint8 velo) {
        MessageInfo result;
        MidiMessage toCopy = MidiMessage::noteOn (channel, note, velo);
        std::shared_ptr<juce::MidiMessage> noteOnMessage = std::make_shared<juce::MidiMessage>(toCopy);
        result.message = noteOnMessage;
        int rawDataSize = noteOnMessage->getRawDataSize();
        noteOnMessage->setTimeStamp(timestamp);
        result.metadata = MidiMessageMetadata(noteOnMessage->getRawData(), rawDataSize, timestamp);        
        return result;
    }
    
    MessageInfo noteOff(int timstamp, int channel, Note note, uint8 velo) {
        MessageInfo result;
        MidiMessage toCopy = MidiMessage::noteOff (channel, note, velo);
        std::shared_ptr<juce::MidiMessage> noteOffMessage = std::make_shared<juce::MidiMessage>(toCopy);
        result.message = noteOffMessage;
        int rawDataSize = noteOffMessage->getRawDataSize();
        noteOffMessage->setTimeStamp(timstamp);
        result.metadata = MidiMessageMetadata(noteOffMessage->getRawData(), rawDataSize, timstamp);
        return result;
    }
    
    MessageInfo allNotesOff(int timstamp, int channel) {
        MessageInfo result;
        MidiMessage toCopy = MidiMessage::allNotesOff(channel);
        std::shared_ptr<juce::MidiMessage> allNotesOffMessage = std::make_shared<juce::MidiMessage>(toCopy);
        result.message = allNotesOffMessage;
        int rawDataSize = allNotesOffMessage->getRawDataSize();
        allNotesOffMessage->setTimeStamp(timstamp);
        result.metadata = MidiMessageMetadata(allNotesOffMessage->getRawData(), rawDataSize, timstamp);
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
        expectEquals(999ull, ptr->noteInfo->lengthInSamples);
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
        expectEquals(999ull, ptr->noteInfo->lengthInSamples);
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
        expectEquals(1ull, ptr->positionInSamples);
        expect(!ptr->newTempo.has_value());
        expect(!ptr->newTimeSignature.has_value());
        expect(ptr->noteInfo.has_value());
        expectEquals(static_cast<int>(Note::A0), ptr->noteInfo->noteNumber);
        expectEquals(999ull, ptr->noteInfo->lengthInSamples);
        expectEquals(static_cast<uint8>(33), ptr->noteInfo->velocity);
        expect(it.hasNext());
        
        ptr = it.getAndRemoveNext();
        expectEquals(1, ptr->channel);
        expectEquals(1011ull, ptr->positionInSamples);
        expect(!ptr->newTempo.has_value());
        expect(!ptr->newTimeSignature.has_value());
        expect(ptr->noteInfo.has_value());
        expectEquals(static_cast<int>(Note::A0), ptr->noteInfo->noteNumber);
        expectEquals(99989ull, ptr->noteInfo->lengthInSamples);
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
        expectEquals(1ull, ptr->positionInSamples);
        expect(!ptr->newTempo.has_value());
        expect(!ptr->newTimeSignature.has_value());
        expect(ptr->noteInfo.has_value());
        expectEquals(static_cast<int>(Note::A0), ptr->noteInfo->noteNumber);
        expectEquals(1049ull, ptr->noteInfo->lengthInSamples);
        expectEquals(static_cast<uint8>(32), ptr->noteInfo->velocity);
        expect(it.hasNext());
        
        ptr = it.getAndRemoveNext();
        expectEquals(1, ptr->channel);
        expectEquals(1011ull, ptr->positionInSamples);
        expect(!ptr->newTempo.has_value());
        expect(!ptr->newTimeSignature.has_value());
        expect(ptr->noteInfo.has_value());
        expectEquals(static_cast<int>(Note::A0), ptr->noteInfo->noteNumber);
        expectEquals(100039ull, ptr->noteInfo->lengthInSamples);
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
        unsigned long long expectedStartTime = 1;
        MidiEventPtr ptr = it.getAndRemoveNext();
        expectEquals(1, ptr->channel);
        expectEquals(expectedStartTime, ptr->positionInSamples);
        expect(!ptr->newTempo.has_value());
        expect(!ptr->newTimeSignature.has_value());
        expect(ptr->noteInfo.has_value());
        expectEquals(static_cast<int>(Note::A0), ptr->noteInfo->noteNumber);
        expectEquals(1049ull, ptr->noteInfo->lengthInSamples);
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
        expectEquals(1049ull, ptr->noteInfo->lengthInSamples);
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
        expectEquals(1049ull, ptr->noteInfo->lengthInSamples);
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
        expectEquals(1049ull, ptr->noteInfo->lengthInSamples);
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
    
    void testMultipleNotesInSameChannel() {
        std::shared_ptr<MuseSoundsEventBuffer> buffer = std::make_shared<MuseSoundsEventBuffer>();
 
        MuseSoundsEventGenerator generator(buffer);
        int channel = 1;
        
        
        MessageInfo message1 = noteOn(0, channel, Note::MIN, 32);
        generator.processMidiMessage(1, message1.metadata);
        expectEquals(generator.getTotalIncompleteEvents(), 1);
        expectEquals(buffer->size(), 0);
        
        MessageInfo message3 = noteOn(0, channel, Note::C5, 34);
        generator.processMidiMessage(2, message3.metadata);
        expectEquals(generator.getTotalIncompleteEvents(), 2);
        expectEquals(buffer->size(), 0);
        
        MessageInfo message5 = noteOn(0, channel, Note::C1, 100);
        generator.processMidiMessage(50, message5.metadata);
        expectEquals(generator.getTotalIncompleteEvents(), 3);
        expectEquals(buffer->size(), 0);
        
        
        MessageInfo message2 = noteOn(0, channel, Note::MAX, 33);
        generator.processMidiMessage(55, message2.metadata);
        expectEquals(generator.getTotalIncompleteEvents(), 4);
        expectEquals(buffer->size(), 0);
        
        
        MessageInfo message8 = noteOff(0, channel, Note::C5, 100);
        generator.processMidiMessage(60, message8.metadata);
        expectEquals(generator.getTotalIncompleteEvents(), 3);
        expectEquals(buffer->size(), 1);
        
        MessageInfo message4 = noteOn(0, channel, Note::D2, 92);
        generator.processMidiMessage(75, message4.metadata);
        expectEquals(generator.getTotalIncompleteEvents(), 4);
        expectEquals(buffer->size(), 1);
        

        MessageInfo message7 = noteOff(0, channel, Note::MAX, 100);
        generator.processMidiMessage(150, message7.metadata);
        expectEquals(generator.getTotalIncompleteEvents(), 3);
        expectEquals(buffer->size(), 2);

        
        MessageInfo message9 = noteOff(0, channel, Note::D2, 100);
        generator.processMidiMessage(200, message9.metadata);
        expectEquals(generator.getTotalIncompleteEvents(), 2);
        expectEquals(buffer->size(), 3);
        
        MessageInfo message6 = noteOff(0, channel, Note::MIN, 100);
        generator.processMidiMessage(300, message6.metadata);
        expectEquals(generator.getTotalIncompleteEvents(), 1);
        expectEquals(buffer->size(), 4);
        
        
        MessageInfo message10 = noteOff(0, channel, Note::C1, 100);
        generator.processMidiMessage(100, message10.metadata);
        expectEquals(generator.getTotalIncompleteEvents(), 0);
        expectEquals(buffer->size(), 5);
        
        MuseSoundsEvent expected1;
        expected1.channel = channel;
        expected1.noteInfo = NoteInfo();
        expected1.positionInSamples = 1;
        expected1.noteInfo->noteNumber = Note::MIN;
        expected1.noteInfo->velocity = 32;
        expected1.noteInfo->lengthInSamples=299;
        
        MuseSoundsEvent expected2;
        expected2.channel = channel;
        expected2.noteInfo = NoteInfo();
        expected2.positionInSamples = 2;
        expected2.noteInfo->noteNumber = Note::C5;
        expected2.noteInfo->velocity = 34;
        expected2.noteInfo->lengthInSamples = 58;

        MuseSoundsEvent expected3;
        expected3.channel = channel;
        expected3.noteInfo = NoteInfo();
        expected3.positionInSamples = 50;
        expected3.noteInfo->noteNumber = Note::C1;
        expected3.noteInfo->velocity = 100;
        expected3.noteInfo->lengthInSamples = 50;
        

        MuseSoundsEvent expected4;
        expected4.channel = channel;
        expected4.noteInfo = NoteInfo();
        expected4.positionInSamples = 55;
        expected4.noteInfo->noteNumber = Note::MAX;
        expected4.noteInfo->velocity = 33;
        expected4.noteInfo->lengthInSamples = 95;
        
        MuseSoundsEvent expected5;
        expected5.channel = channel;
        expected5.noteInfo = NoteInfo();
        expected5.positionInSamples = 75;
        expected5.noteInfo->noteNumber = Note::D2;
        expected5.noteInfo->velocity = 92;
        expected5.noteInfo->lengthInSamples = 125;
        
        //validate events
        auto it = buffer->getEvents(1, 2000000);
        MidiEventPtr ptr = it.getAndRemoveNext();
        expectEquals(*ptr, expected1);
        expect(it.hasNext());
        
        ptr = it.getAndRemoveNext();
        expectEquals(*ptr, expected2);
        expect(it.hasNext());
        
        ptr = it.getAndRemoveNext();
        expectEquals(*ptr, expected3);
        expect(it.hasNext());
        
        ptr = it.getAndRemoveNext();
        expectEquals(*ptr, expected4);
        expect(it.hasNext());
        
        ptr = it.getAndRemoveNext();
        expectEquals(*ptr, expected5);
        expect(!it.hasNext());
    }
    
    
    void testProcessAllNotesOffEvent() {
        std::shared_ptr<MuseSoundsEventBuffer> buffer = std::make_shared<MuseSoundsEventBuffer>();
 
        MuseSoundsEventGenerator generator(buffer);
        int channel = 1;

        
        MessageInfo message1 = noteOn(0, channel, Note::MIN, 32);
        generator.processMidiMessage(1, message1.metadata);
        expectEquals(generator.getTotalIncompleteEvents(), 1);
        expectEquals(buffer->size(), 0);
        
        MessageInfo message3 = noteOn(0, channel, Note::C5, 34);
        generator.processMidiMessage(2, message3.metadata);
        expectEquals(generator.getTotalIncompleteEvents(), 2);
        expectEquals(buffer->size(), 0);
        
        MessageInfo message5 = noteOn(0, channel, Note::C1, 100);
        generator.processMidiMessage(50, message5.metadata);
        expectEquals(generator.getTotalIncompleteEvents(), 3);
        expectEquals(buffer->size(), 0);
        
        
        MessageInfo message2 = noteOn(0, channel, Note::MAX, 33);
        generator.processMidiMessage(55, message2.metadata);
        expectEquals(generator.getTotalIncompleteEvents(), 4);
        expectEquals(buffer->size(), 0);
        
        
        MessageInfo message8 = noteOff(0, channel, Note::C5, 100);
        generator.processMidiMessage(60, message8.metadata);
        expectEquals(generator.getTotalIncompleteEvents(), 3);
        expectEquals(buffer->size(), 1);
        
        MessageInfo message4 = noteOn(0, channel, Note::D2, 92);
        generator.processMidiMessage(75, message4.metadata);
        expectEquals(generator.getTotalIncompleteEvents(), 4);
        expectEquals(buffer->size(), 1);
                
        
        MessageInfo message10 = noteOff(0, channel, Note::C1, 100);
        generator.processMidiMessage(100, message10.metadata);
        expectEquals(generator.getTotalIncompleteEvents(), 3);
        expectEquals(buffer->size(), 2);
        
        MessageInfo message11 = allNotesOff(0, channel);
        generator.processMidiMessage(125, message11.metadata);
        expectEquals(generator.getTotalIncompleteEvents(), 0);
        expectEquals(buffer->size(), 5);
        

        
        MuseSoundsEvent expected1;
        expected1.channel = channel;
        expected1.noteInfo = NoteInfo();
        expected1.positionInSamples = 1;
        expected1.noteInfo->noteNumber = Note::MIN;
        expected1.noteInfo->velocity = 32;
        expected1.noteInfo->lengthInSamples=124;
        
        MuseSoundsEvent expected2;
        expected2.channel = channel;
        expected2.noteInfo = NoteInfo();
        expected2.positionInSamples = 2;
        expected2.noteInfo->noteNumber = Note::C5;
        expected2.noteInfo->velocity = 34;
        expected2.noteInfo->lengthInSamples = 58;

        MuseSoundsEvent expected3;
        expected3.channel = channel;
        expected3.noteInfo = NoteInfo();
        expected3.positionInSamples = 50;
        expected3.noteInfo->noteNumber = Note::C1;
        expected3.noteInfo->velocity = 100;
        expected3.noteInfo->lengthInSamples = 50;
        

        MuseSoundsEvent expected4;
        expected4.channel = channel;
        expected4.noteInfo = NoteInfo();
        expected4.positionInSamples = 55;
        expected4.noteInfo->noteNumber = Note::MAX;
        expected4.noteInfo->velocity = 33;
        expected4.noteInfo->lengthInSamples = 70;
        
        MuseSoundsEvent expected5;
        expected5.channel = channel;
        expected5.noteInfo = NoteInfo();
        expected5.positionInSamples = 75;
        expected5.noteInfo->noteNumber = Note::D2;
        expected5.noteInfo->velocity = 92;
        expected5.noteInfo->lengthInSamples = 50;
        
        //validate events
        auto it = buffer->getEvents(1, 2000000);
        MidiEventPtr ptr = it.getAndRemoveNext();
        expectEquals(*ptr, expected1);
        expect(it.hasNext());
        
        ptr = it.getAndRemoveNext();
        expectEquals(*ptr, expected2);
        expect(it.hasNext());
        
        ptr = it.getAndRemoveNext();
        expectEquals(*ptr, expected3);
        expect(it.hasNext());
        
        ptr = it.getAndRemoveNext();
        expectEquals(*ptr, expected4);
        expect(it.hasNext());
        
        ptr = it.getAndRemoveNext();
        expectEquals(*ptr, expected5);
        expect(!it.hasNext());
    }
};
 
// Creating a static instance will automatically add the instance to the array
// returned by UnitTest::getAllTests(), so the test will be included when you call
// UnitTestRunner::runAllTests()
static MuseSoundsEventGeneratorTest test;

