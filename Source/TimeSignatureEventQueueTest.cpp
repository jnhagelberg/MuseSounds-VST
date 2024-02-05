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
        
        beginTest("testFindLastEventBeforeWithOneEvent");
        testFindLastEventBeforeWithOneEvent();

        
        beginTest("testFindLastEventBeforeWithTwoEvents");
        testFindLastEventBeforeWithTwoEvents();
        
        beginTest("testFindLastEventBeforeWithThreeEvents");
        testFindLastEventBeforeWithThreeEvents();

        beginTest("testFindLastEventBeforeWithMultipleEventsAtSameTimestamp");
        testFindLastEventBeforeWithMultipleEventsAtSameTimestamp();
        
        beginTest("testGetInitialPlaybackInfoWhenNoEventsBeforeTimestamp");
        testGetInitialPlaybackInfoWhenNoRelevantEventsBeforeTimestamp();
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
        std::optional<MidiEvent> event = queue.remove();
        expect(event.has_value());
        expectEquals(event0, *event);
        
        event = queue.remove();
        expect(event.has_value());
        expectEquals(event3, *event);
        
        event = queue.remove();
        expect(event.has_value());
        expectEquals(event5, *event);
        
        event = queue.remove();
        expect(event.has_value());
        expectEquals(event6, *event);
        
        event = queue.remove();
        expect(! event.has_value());
        
    }
    
                         
                         
                         
    void testGetInitialPlaybackInfoWhenNoRelevantEventsBeforeTimestamp() {
        MidiData data;
        double sampleRate = 44100;
        data.setSampleRate(sampleRate);
        MidiEvent event = MidiEvent(37, 37);
        PlaybackInfo defaults;
        defaults.beatsPerMeasure = 4;
        defaults.tempo = 80.0;
        std::shared_ptr<BeatIterator> it = data.getBeatIterator(defaults);
        expectEquals(it->getCurrentPlaybackInfo(),  defaults);
        expectEq(0, it->getSampleNumber());
        expectEquals(1, it->getMeasureNumber());
        expectWithinAbsoluteError(1.0, it->getPreciseMeasureNumber(), .001);
                                  
    }
             
    void expectEq(unsigned long long expected, unsigned long long found) {
        expect(expected == found);
    }
    
  double samplesToSeconds(unsigned long long samples, double sampleRate) {
      return samples / sampleRate;
    }
                                  
    void testFindLastEventBeforeWithNoEvents() {
        MidiData data;
        expect(!data.findLastEventBefore(5).has_value());
        expect(!data.findLastEventBefore(0).has_value());
        expect(!data.findLastEventBefore(17).has_value());
    }
    
    void testFindLastEventBeforeWithOneEvent() {
        MidiData data;
        MidiEvent event = MidiEvent(37, 37);
        data.addEvent(event);
        std::optional<EventIterator> found = data.findLastEventBefore(37);
        expect(! found.has_value());
        found = data.findLastEventBefore(5);
        
        expect(! found.has_value());
        found = data.findLastEventBefore(100);
        expect(found.has_value());
        expect(**found == event);
        found = data.findLastEventBefore(38);
        expect(found.has_value());
        expect(**found == event);
 
        
        MidiData data2;
        MidiEvent event2 = MidiEvent(0, 37);
        data2.addEvent(event2);
        expect(!data.findLastEventBefore(0).has_value());
        expect(!data.findLastEventBefore(0).has_value());
        
    }
    

    void testFindLastEventBeforeWithTwoEvents() {
        MidiData data;
        MidiEvent event1 = MidiEvent(37, 37);
        data.addEvent(event1);
        
        MidiEvent event2 = MidiEvent(50, 50);
        data.addEvent(event2);
                      
                      
        expect(!data.findLastEventBefore(37).has_value());
        expect(!data.findLastEventBefore(36).has_value());
         
        std::optional<EventIterator> found = data.findLastEventBefore(38);
        expect(found.has_value());
        expect(**found == event1);
        
        found = data.findLastEventBefore(49);
        expect(found.has_value());
        expect(**found == event1);
                      
        found = data.findLastEventBefore(50);
        expect(found.has_value());
        expect(**found == event1);
                
                      
        found = data.findLastEventBefore(51);
        expect(found.has_value());
        expect(**found == event2);
    }
    
    void testFindLastEventBeforeWithThreeEvents() {
        
        MidiData data;
        MidiEvent event1 = MidiEvent(37, 37);
        data.addEvent(event1);
        
        MidiEvent event2 = MidiEvent(50, 50);
        data.addEvent(event2);
        
        MidiEvent event3 = MidiEvent(61, 61);
        data.addEvent(event3);
        
        expect(!data.findLastEventBefore(37).has_value());
        expect(!data.findLastEventBefore(36).has_value());
        
        std::optional<EventIterator> found = data.findLastEventBefore(49);
        expect(found.has_value());
        expect(**found == event1);
                      
        found = data.findLastEventBefore(50);
        expect(found.has_value());
        expect(**found == event1);
                
                      
        found = data.findLastEventBefore(51);
        expect(found.has_value());
        expect(**found == event2);
        
        found = data.findLastEventBefore(60);
        expect(found.has_value());
        expect(**found == event2);
        
        found = data.findLastEventBefore(61);
        expect(found.has_value());
        expect(**found == event2);

        
        found = data.findLastEventBefore(62);
        expect(found.has_value());
        expect(**found == event3);

    }
    
    void testFindLastEventBeforeWithMultipleEventsAtSameTimestamp() {
        MidiData data;
        MidiEvent event1 = MidiEvent(37, 37);
        data.addEvent(event1);
        
        MidiEvent event2 = MidiEvent(37, 50);
        data.addEvent(event2);
        
        MidiEvent event3 = MidiEvent(50, 41);
        data.addEvent(event3);
        
        
        expect(!data.findLastEventBefore(37).has_value());
        expect(!data.findLastEventBefore(36).has_value());

        std::optional<EventIterator> found = data.findLastEventBefore(38);
        expect(found.has_value());
        expect(**found == event2);
        
        
        found = data.findLastEventBefore(49);
        expect(found.has_value());
        expect(**found == event2);
            
        found = data.findLastEventBefore(50);
        expect(found.has_value());
        expect(**found == event2);
          
            
        found = data.findLastEventBefore(51);
        expect(found.has_value());
        expect(**found == event3);
    }
    
    void testFindLastEventBeforeWithManyEvents() {
        MidiData data;
        MidiEvent event1 = MidiEvent(1, 1);
        data.addEvent(event1);
        
        MidiEvent event2 = MidiEvent(1, 2);
        data.addEvent(event2);

        MidiEvent event3 = MidiEvent(1, 3);
        data.addEvent(event3);

        MidiEvent event4 = MidiEvent(3, 4);
        data.addEvent(event4);

        MidiEvent event5 = MidiEvent(3, 5);
        data.addEvent(event5);

        MidiEvent event6 = MidiEvent(3, 6);
        data.addEvent(event6);

        MidiEvent event7 = MidiEvent(5, 7);
        data.addEvent(event7);

        MidiEvent event8 = MidiEvent(5, 8);
        data.addEvent(event8);

        MidiEvent event9 = MidiEvent(5, 9);
        data.addEvent(event9);

        MidiEvent event10 = MidiEvent(7, 10);
        data.addEvent(event10);

        MidiEvent event11 = MidiEvent(7, 11);
        data.addEvent(event11);

        MidiEvent event12 = MidiEvent(7, 12);
        data.addEvent(event12);

        MidiEvent event13 = MidiEvent(11, 13);
        data.addEvent(event13);

        expect(!data.findLastEventBefore(1).has_value());
        
        std::optional<EventIterator> found = data.findLastEventBefore(10);
        expect(found.has_value());
        expect(**found == event12);
        
        found = data.findLastEventBefore(11);
        expect(found.has_value());
        expect(**found == event12);
        
        found = data.findLastEventBefore(12);
        expect(found.has_value());
        expect(**found == event13);
        
        found = data.findLastEventBefore(4);
        expect(found.has_value());
        expect(**found == event6);
        found = data.findLastEventBefore(5);
        expect(found.has_value());
        expect(**found == event6);
        found = data.findLastEventBefore(6);
        expect(found.has_value());
        expect(**found == event9);

    }
};


// Creating a static instance will automatically add the instance to the array
// returned by UnitTest::getAllTests(), so the test will be included when you call
// UnitTestRunner::runAllTests()

static TimeSignatureEventQueueTest test;
