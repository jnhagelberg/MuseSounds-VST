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
    
    void expectEquals(std::shared_ptr<const MuseSoundsEvent> event1Ptr, std::shared_ptr<const MuseSoundsEvent> event2Ptr) {
        MuseSoundsEvent event1 = *event1Ptr;
        const MuseSoundsEvent event2 = *event2Ptr;
        juce::UnitTest::expectEquals(event1, event2);
    }
    
    void addEvent(MidiEventMap &map, std::shared_ptr<MuseSoundsEvent> event) {
        map.insert({event->positionInSamples, event});
    }
    void testSimpleRemove() {
        MidiEventMap midiEvents;

        std::shared_ptr<MuseSoundsEvent> event0 = createTimeSignatureEvent(0, 4);
        addEvent(midiEvents, event0);
        
        std::shared_ptr<MuseSoundsEvent> event1 = createTempoEvent(0, 120.0);
        addEvent(midiEvents, event1);
        
        std::shared_ptr<MuseSoundsEvent> event2 = createNoteEvent(5, Note::B1);
        addEvent(midiEvents, event2);
        
        std::shared_ptr<MuseSoundsEvent> event3 = createTimeSignatureEvent(6, 3);
        addEvent(midiEvents, event3);

        std::shared_ptr<MuseSoundsEvent> event4 = createNoteEvent(10, Note::B0);
        addEvent(midiEvents, event4);
        
        
        std::shared_ptr<MuseSoundsEvent> event5 = createTimeSignatureEvent(11, 4);
        addEvent(midiEvents, event5);
        
        std::shared_ptr<MuseSoundsEvent> event6 = createTimeSignatureEvent(11, 5);
        addEvent(midiEvents, event6);

        std::shared_ptr<MuseSoundsEvent> event7 = createNoteEvent(12, Note::B0);
        addEvent(midiEvents, event7);
        
        MidiEventIterator begin = midiEvents.begin();
        MidiEventIterator end = midiEvents.end();
        NonNoteEventEventQueue queue(begin, end);
        
        MidiEventPtr event = queue.peek();
        expect(event != nullptr);
        expectEquals(event0, event);
        
        event = queue.remove();
        expect(event != nullptr);
        expectEquals(event0, event);
        
        
        event = queue.peek();
        expect(event != nullptr);
        expectEquals(event1, event);
        
        event = queue.remove();
        expect(event != nullptr);
        expectEquals(event1, event);
        
        
        event = queue.peek();
        expect(event != nullptr);
        expectEquals(event3, event);
        
        event = queue.remove();
        expect(event != nullptr);
        expectEquals(event3, event);
        
        event = queue.peek();
        expect(event != nullptr);
        expectEquals(event5, event);
        
        event = queue.remove();
        expect(event != nullptr);
        expectEquals(event5, event);
        
        event = queue.peek();
        expect(event != nullptr);
        expectEquals(event6, event);
        
        event = queue.remove();
        expect(event != nullptr);
        expectEquals(event6, event);
        
        event = queue.remove();
        expect(event == nullptr);
        
        event = queue.peek();
        expect(event == nullptr);
    }
    
    void testRemoveIfTimstampLessThanOrEqualTo() {
        MidiEventMap midiEvents;
        
        std::shared_ptr<MuseSoundsEvent> event0 = createTimeSignatureEvent(3, 4);
        addEvent(midiEvents, event0);
        
        std::shared_ptr<MuseSoundsEvent> event1 = createNoteEvent(3, Note::C1);
        addEvent(midiEvents, event1);
        
        std::shared_ptr<MuseSoundsEvent> event2 = createTempoEvent(3, 120.0);
        addEvent(midiEvents, event2);
        
        std::shared_ptr<MuseSoundsEvent> event3 = createNoteEvent(5, Note::C1);
        addEvent(midiEvents, event3);
        
        std::shared_ptr<MuseSoundsEvent> event4 = createTimeSignatureEvent(10, 3);
        addEvent(midiEvents, event4);
        
        std::shared_ptr<MuseSoundsEvent> event5 = createNoteEvent(15, Note::B1);
        addEvent(midiEvents, event5);
        
        std::shared_ptr<MuseSoundsEvent> event6 = createTimeSignatureEvent(20, 3);
        addEvent(midiEvents, event6);
        
        
        //test iterate through all
        MidiEventIterator begin = midiEvents.begin();
        MidiEventIterator end = midiEvents.end();
        
        assertEventsFoundWithRemoveIfLessThanOrEqual(NonNoteEventEventQueue(begin, end), 20, {event0, event2, event4, event6});
        assertEventsFoundWithRemoveIfLessThanOrEqual(NonNoteEventEventQueue(begin, end), 19, {event0, event2, event4});
        assertEventsFoundWithRemoveIfLessThanOrEqual(NonNoteEventEventQueue(begin, end), 10, {event0, event2, event4});
        assertEventsFoundWithRemoveIfLessThanOrEqual(NonNoteEventEventQueue(begin, end), 3, {event0, event2});
        assertEventsFoundWithRemoveIfLessThanOrEqual(NonNoteEventEventQueue(begin, end), 2, {});

        begin = midiEvents.begin();
        end = midiEvents.end();
        NonNoteEventEventQueue queue(begin, end);
        
        for(int i = 0; i < 3; i++) {
            MidiEventPtr event = queue.removeIfTimestampLessThanOrEqualTo(i);
            expect(event == nullptr);
        }
        
       
        MidiEventPtr event = queue.removeIfTimestampLessThanOrEqualTo(3);
        expect(event != nullptr);
        expectEquals(event0, event);
        
        event = queue.removeIfTimestampLessThanOrEqualTo(3);
        expect(event != nullptr);
        expectEquals(event2, event);
        
        event = queue.removeIfTimestampLessThanOrEqualTo(3);
        expect(event == nullptr);
        
        for(int i = 4; i < 10; i++) {
            MidiEventPtr event = queue.removeIfTimestampLessThanOrEqualTo(i);
            expect(event == nullptr);
        }
        event = queue.removeIfTimestampLessThanOrEqualTo(50);
        expect(event != nullptr);
        expectEquals(event4, event);
        
        event = queue.removeIfTimestampLessThanOrEqualTo(50);
        expectEquals(event6, event);

        event = queue.removeIfTimestampLessThanOrEqualTo(50);
        expect(event == nullptr);
        
    }
    
    void testRemoveIfTimestampEqualTo() {
        MidiEventMap midiEvents;
        
        std::shared_ptr<MuseSoundsEvent> event0 = createTimeSignatureEvent(3, 4);
        addEvent(midiEvents, event0);
        
        std::shared_ptr<MuseSoundsEvent> event1 = createNoteEvent(3, Note::C1);
        addEvent(midiEvents, event1);
        
        std::shared_ptr<MuseSoundsEvent> event2 = createTempoEvent(3, 120.0);
        addEvent(midiEvents, event2);
        
        std::shared_ptr<MuseSoundsEvent> event3 = createNoteEvent(5, Note::C1);
        addEvent(midiEvents, event3);
        
        std::shared_ptr<MuseSoundsEvent> event4 = createTimeSignatureEvent(10, 3);
        addEvent(midiEvents, event4);
        
        std::shared_ptr<MuseSoundsEvent> event5 = createNoteEvent(15, Note::B1);
        addEvent(midiEvents, event5);
        
        std::shared_ptr<MuseSoundsEvent> event6 = createTimeSignatureEvent(20, 3);
        addEvent(midiEvents, event6);
        
        MidiEventIterator begin = midiEvents.begin();
        MidiEventIterator end = midiEvents.end();
        NonNoteEventEventQueue queue(begin, end);
        
        MidiEventPtr event = queue.removeIfTimestampEqualTo(4);
        expect(event == nullptr);
        
        event = queue.removeIfTimestampEqualTo(2);
        expect(event == nullptr);
        
        event = queue.removeIfTimestampEqualTo(3);
        expect(event != nullptr);
        expectEquals(event0, event);
        
        event = queue.removeIfTimestampEqualTo(3);
        expect(event != nullptr);
        expectEquals(event2, event);
        
        event = queue.removeIfTimestampEqualTo(8);
        expect(event == nullptr);

        event = queue.removeIfTimestampEqualTo(11);
        expect(event == nullptr);
        
        event = queue.removeIfTimestampEqualTo(20);
        expect(event == nullptr);
        
        event = queue.removeIfTimestampEqualTo(10);
        expect(event != nullptr);
        expectEquals(event4, event);

        event = queue.removeIfTimestampEqualTo(20);
        expect(event != nullptr);
        expectEquals(event6, event);
    }
       
    
    void assertEventsFoundWithRemoveIfLessThanOrEqual(NonNoteEventEventQueue queue, unsigned long long ts, std::vector<std::shared_ptr<MuseSoundsEvent>> expected) {
        for(int i = 0; i < expected.size(); i++) {
            MidiEventPtr foundPtr = queue.removeIfTimestampLessThanOrEqualTo(ts);
            std::shared_ptr<MuseSoundsEvent> expectedEvent = expected[i];
            expect(foundPtr != nullptr);
            
            juce::UnitTest::expectEquals(*foundPtr, *expectedEvent);
            
        }
        MidiEventPtr found = queue.removeIfTimestampLessThanOrEqualTo(ts);
        expect(found == nullptr);
    }

    void assertEventsFoundWithRemoveIfEqual(NonNoteEventEventQueue queue, unsigned long long ts, std::vector<std::shared_ptr<MuseSoundsEvent>> expected) {
        for(int i = 0; i < expected.size(); i++) {
            MidiEventPtr found = queue.removeIfTimestampEqualTo(ts);
            std::shared_ptr<MuseSoundsEvent> expectedEvent = expected[i];
            expect(found != nullptr);
            juce::UnitTest::expectEquals(*found, *expectedEvent);
        }
        MidiEventPtr found = queue.removeIfTimestampLessThanOrEqualTo(ts);
        expect(found == nullptr);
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
