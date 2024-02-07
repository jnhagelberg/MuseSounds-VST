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
        
        beginTest("testRemoveIfBefore");
        testRemoveIfBefore();
        
    }
    
    void testSimpleRemove() {
        std::vector<MidiEvent> midiEvents;

        MidiEvent event0 = createTimeSignatureEvent(0, 4);
        midiEvents.push_back(event0);
        
        MidiEvent event1 = createTempoEvent(0, 120.0);
        midiEvents.push_back(event1);
        
        MidiEvent event2 = createNoteEvent(5, Note::B1);
        midiEvents.push_back(event2);
        
        MidiEvent event3 = createTimeSignatureEvent(6, 3);
        midiEvents.push_back(event3);

        MidiEvent event4 = createNoteEvent(10, Note::B0);
        midiEvents.push_back(event4);
        
        
        MidiEvent event5 = createTimeSignatureEvent(11, 4);
        midiEvents.push_back(event5);
        
        MidiEvent event6 = createTimeSignatureEvent(11, 5);
        midiEvents.push_back(event6);

        MidiEvent event7 = createNoteEvent(12, Note::B0);
        midiEvents.push_back(event7);
        
        EventIterator begin = midiEvents.begin();
        EventIterator end = midiEvents.end();
        TimeSignatureEventQueue queue(begin, end);
        
        //test simple iteration
        std::optional<MidiEvent> event = queue.peek();
        expect(event.has_value());
        expectEquals(event0, *event);
        
        event = queue.remove();
        expect(event.has_value());
        expectEquals(event0, *event);
        
        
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
    
    void testRemoveIfBefore() {
        std::vector<MidiEvent> midiEvents;
        
        MidiEvent event0 = createTimeSignatureEvent(3, 4);
        midiEvents.push_back(event0);
        
        MidiEvent event1 = createTempoEvent(3, 120.0);
        midiEvents.push_back(event1);
        
        MidiEvent event2 = createNoteEvent(5, Note::B1);
        midiEvents.push_back(event2);
        
        MidiEvent event3 = createTimeSignatureEvent(10, 3);
        midiEvents.push_back(event3);
        
        
        EventIterator begin = midiEvents.begin();
        EventIterator end = midiEvents.end();
        TimeSignatureEventQueue queue(begin, end);
        
        for(int i = 0; i < 3; i++) {
            std::optional<MidiEvent> event = queue.removeIfTimestampLessThanOrEqualTo(i);
            expect(! event.has_value());
        }
        
       
        std::optional<MidiEvent> event = queue.removeIfTimestampLessThanOrEqualTo(3);
        expect(event.has_value());
        expectEquals(event0, *event);
        
        event = queue.removeIfTimestampLessThanOrEqualTo(3);
        expect(!event.has_value());
        
        for(int i = 4; i < 10; i++) {
            std::optional<MidiEvent> event = queue.removeIfTimestampLessThanOrEqualTo(i);
            expect(! event.has_value());
        }
        event = queue.removeIfTimestampLessThanOrEqualTo(50);
        expect(event.has_value());
        expectEquals(event3, *event);
        
        event = queue.removeIfTimestampLessThanOrEqualTo(50);
        expect(!event.has_value());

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
