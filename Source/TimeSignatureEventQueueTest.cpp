//
//  TimeSignatureEventQueueTest.cpp
//  MuseSoundsExplorer
//
//  Created by Jeff Hagelberg on 2/2/24.
//

#include <stdio.h>
#include "MidiData.h"

#include <JuceHeader.h>
#include "TestUtils.h"

class TimeSignatureEventQueueTest  : public juce::UnitTest
{
public:
    TimeSignatureEventQueueTest()  : juce::UnitTest ("Tests for TimeSignatureEventQueueTest") {}
    
    ~TimeSignatureEventQueueTest() override {
        
    }
    
    void runTest() override {
        
        beginTest("testSimpleRemove");
        testSimpleRemove();
        
        beginTest("testRemoveIfTimstampLessThanOrEqualTo");
        testRemoveIfTimstampLessThanOrEqualTo();
        
        
        beginTest("testRemoveIfTimestampEqualTo");
        testRemoveIfTimestampEqualTo();
        
    }
    
    void expectEquals(std::shared_ptr<const MidiEvent> event1Ptr, std::shared_ptr<const MidiEvent> event2Ptr) {
        MidiEvent event1 = *event1Ptr;
        const MidiEvent event2 = *event2Ptr;
        juce::UnitTest::expectEquals(event1, event2);
    }
    
    void testSimpleRemove() {
        std::vector<std::shared_ptr<const MidiEvent>> midiEvents;

        std::shared_ptr<MidiEvent> event0 = createTimeSignatureEvent(0, 4);
        midiEvents.push_back(event0);
        
        std::shared_ptr<MidiEvent> event1 = createTempoEvent(0, 120.0);
        midiEvents.push_back(event1);
        
        std::shared_ptr<MidiEvent> event2 = createNoteEvent(5, Note::B1);
        midiEvents.push_back(event2);
        
        std::shared_ptr<MidiEvent> event3 = createTimeSignatureEvent(6, 3);
        midiEvents.push_back(event3);

        std::shared_ptr<MidiEvent> event4 = createNoteEvent(10, Note::B0);
        midiEvents.push_back(event4);
        
        
        std::shared_ptr<MidiEvent> event5 = createTimeSignatureEvent(11, 4);
        midiEvents.push_back(event5);
        
        std::shared_ptr<MidiEvent> event6 = createTimeSignatureEvent(11, 5);
        midiEvents.push_back(event6);

        std::shared_ptr<MidiEvent> event7 = createNoteEvent(12, Note::B0);
        midiEvents.push_back(event7);
        
        EventIterator begin = midiEvents.begin();
        EventIterator end = midiEvents.end();
        NonNoteEventEventQueue queue(begin, end);
        
        AbstractEventQueue::OptMidiEventPtr event = queue.peek();
        expect(event.has_value());
        expectEquals(event0, *event);
        
        event = queue.remove();
        expect(event.has_value());
        expectEquals(event0, *event);
        
        
        event = queue.peek();
        expect(event.has_value());
        expectEquals(event1, *event);
        
        event = queue.remove();
        expect(event.has_value());
        expectEquals(event1, *event);
        
        
        event = queue.peek();
        expect(event.has_value());
        expectEquals(event3, *event);
        
        event = queue.remove();
        expect(event.has_value());
        expectEquals(event3, *event);
        
        event = queue.peek();
        expect(event.has_value());
        expectEquals(event5, *event);
        
        event = queue.remove();
        expect(event.has_value());
        expectEquals(event5, *event);
        
        event = queue.peek();
        expect(event.has_value());
        expectEquals(event6, *event);
        
        event = queue.remove();
        expect(event.has_value());
        expectEquals(event6, *event);
        
        event = queue.remove();
        expect(! event.has_value());
        
        event = queue.peek();
        expect(! event.has_value());
    }
    
    void testRemoveIfTimstampLessThanOrEqualTo() {
        std::vector<std::shared_ptr<const MidiEvent>> midiEvents;
        
        std::shared_ptr<MidiEvent> event0 = createTimeSignatureEvent(3, 4);
        midiEvents.push_back(event0);
        
        std::shared_ptr<MidiEvent> event1 = createNoteEvent(3, Note::C1);
        midiEvents.push_back(event1);
        
        std::shared_ptr<MidiEvent> event2 = createTempoEvent(3, 120.0);
        midiEvents.push_back(event2);
        
        std::shared_ptr<MidiEvent> event3 = createNoteEvent(5, Note::C1);
        midiEvents.push_back(event3);
        
        std::shared_ptr<MidiEvent> event4 = createTimeSignatureEvent(10, 3);
        midiEvents.push_back(event4);
        
        std::shared_ptr<MidiEvent> event5 = createNoteEvent(15, Note::B1);
        midiEvents.push_back(event5);
        
        std::shared_ptr<MidiEvent> event6 = createTimeSignatureEvent(20, 3);
        midiEvents.push_back(event6);
        
        
        //test iterate through all
        EventIterator begin = midiEvents.begin();
        EventIterator end = midiEvents.end();
        
        assertEventsFoundWithRemoveIfLessThanOrEqual(NonNoteEventEventQueue(begin, end), 20, {event0, event2, event4, event6});
        assertEventsFoundWithRemoveIfLessThanOrEqual(NonNoteEventEventQueue(begin, end), 19, {event0, event2, event4});
        assertEventsFoundWithRemoveIfLessThanOrEqual(NonNoteEventEventQueue(begin, end), 10, {event0, event2, event4});
        assertEventsFoundWithRemoveIfLessThanOrEqual(NonNoteEventEventQueue(begin, end), 3, {event0, event2});
        assertEventsFoundWithRemoveIfLessThanOrEqual(NonNoteEventEventQueue(begin, end), 2, {});

        begin = midiEvents.begin();
        end = midiEvents.end();
        NonNoteEventEventQueue queue(begin, end);
        
        for(int i = 0; i < 3; i++) {
            AbstractEventQueue::OptMidiEventPtr event = queue.removeIfTimestampLessThanOrEqualTo(i);
            expect(! event.has_value());
        }
        
       
        AbstractEventQueue::OptMidiEventPtr event = queue.removeIfTimestampLessThanOrEqualTo(3);
        expect(event.has_value());
        expectEquals(event0, *event);
        
        event = queue.removeIfTimestampLessThanOrEqualTo(3);
        expect(event.has_value());
        expectEquals(event2, *event);
        
        event = queue.removeIfTimestampLessThanOrEqualTo(3);
        expect(!event.has_value());
        
        for(int i = 4; i < 10; i++) {
            AbstractEventQueue::OptMidiEventPtr event = queue.removeIfTimestampLessThanOrEqualTo(i);
            expect(! event.has_value());
        }
        event = queue.removeIfTimestampLessThanOrEqualTo(50);
        expect(event.has_value());
        expectEquals(event4, *event);
        
        event = queue.removeIfTimestampLessThanOrEqualTo(50);
        expectEquals(event6, *event);

        event = queue.removeIfTimestampLessThanOrEqualTo(50);
        expect(!event.has_value());
        
    }
    
    void testRemoveIfTimestampEqualTo() {
        std::vector<std::shared_ptr<const MidiEvent>> midiEvents;
        
        std::shared_ptr<MidiEvent> event0 = createTimeSignatureEvent(3, 4);
        midiEvents.push_back(event0);
        
        std::shared_ptr<MidiEvent> event1 = createNoteEvent(3, Note::C1);
        midiEvents.push_back(event1);
        
        std::shared_ptr<MidiEvent> event2 = createTempoEvent(3, 120.0);
        midiEvents.push_back(event2);
        
        std::shared_ptr<MidiEvent> event3 = createNoteEvent(5, Note::C1);
        midiEvents.push_back(event3);
        
        std::shared_ptr<MidiEvent> event4 = createTimeSignatureEvent(10, 3);
        midiEvents.push_back(event4);
        
        std::shared_ptr<MidiEvent> event5 = createNoteEvent(15, Note::B1);
        midiEvents.push_back(event5);
        
        std::shared_ptr<MidiEvent> event6 = createTimeSignatureEvent(20, 3);
        midiEvents.push_back(event6);
        
        EventIterator begin = midiEvents.begin();
        EventIterator end = midiEvents.end();
        NonNoteEventEventQueue queue(begin, end);
        
        AbstractEventQueue::OptMidiEventPtr event = queue.removeIfTimestampEqualTo(4);
        expect(!event.has_value());
        
        event = queue.removeIfTimestampEqualTo(2);
        expect(!event.has_value());
        
        event = queue.removeIfTimestampEqualTo(3);
        expect(event.has_value());
        expectEquals(event0, *event);
        
        event = queue.removeIfTimestampEqualTo(3);
        expect(event.has_value());
        expectEquals(event2, *event);
        
        event = queue.removeIfTimestampEqualTo(8);
        expect(!event.has_value());

        event = queue.removeIfTimestampEqualTo(11);
        expect(!event.has_value());
        
        event = queue.removeIfTimestampEqualTo(20);
        expect(!event.has_value());
        
        event = queue.removeIfTimestampEqualTo(10);
        expect(event.has_value());
        expectEquals(event4, *event);

        event = queue.removeIfTimestampEqualTo(20);
        expect(event.has_value());
        expectEquals(event6, *event);
    }
       
    
    void assertEventsFoundWithRemoveIfLessThanOrEqual(NonNoteEventEventQueue queue, unsigned long long ts, std::vector<std::shared_ptr<MidiEvent>> expected) {
        for(int i = 0; i < expected.size(); i++) {
            AbstractEventQueue::OptMidiEventPtr optFoundPtr = queue.removeIfTimestampLessThanOrEqualTo(ts);
            std::shared_ptr<MidiEvent> expectedEvent = expected[i];
            expect(optFoundPtr.has_value());
            AbstractEventQueue::MidiEventPtr foundPtr = *optFoundPtr;
            
            juce::UnitTest::expectEquals(*foundPtr, *expectedEvent);
            
        }
        AbstractEventQueue::OptMidiEventPtr found = queue.removeIfTimestampLessThanOrEqualTo(ts);
        expect(!found.has_value());
    }

    void assertEventsFoundWithRemoveIfEqual(NonNoteEventEventQueue queue, unsigned long long ts, std::vector<std::shared_ptr<MidiEvent>> expected) {
        for(int i = 0; i < expected.size(); i++) {
            AbstractEventQueue::OptMidiEventPtr found = queue.removeIfTimestampEqualTo(ts);
            std::shared_ptr<MidiEvent> expectedEvent = expected[i];
            expect(found.has_value());
            //expectEquals(*found, expectedEvent);
            expect(false);
        }
        AbstractEventQueue::OptMidiEventPtr found = queue.removeIfTimestampLessThanOrEqualTo(ts);
        expect(!found.has_value());
    }

    
    void expectEq(unsigned long long expected, unsigned long long found) {
        expect(expected == found);
    }
    
    double samplesToSeconds(unsigned long long samples, double sampleRate) {
      return samples / sampleRate;
    }

    

};


// Creating a static instance will automatically add the instance to the array
// returned by UnitTest::getAllTests(), so the test will be included when you call
// UnitTestRunner::runAllTests()

static TimeSignatureEventQueueTest test;
