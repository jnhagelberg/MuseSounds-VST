//
//  MidiEventTest.cpp
//  MuseSoundsExplorer
//
//  Created by Jeff Hagelberg on 2/2/24.
//

#include <stdio.h>

#include "MidiEvent.h"

#include <JuceHeader.h>

class MidiEventTest  : public juce::UnitTest
{
public:
    MidiEventTest()  : juce::UnitTest ("Tests for MidiEvent") {}
    
    ~MidiEventTest() override {
        
    }
    
    void runTest() override {
        
        beginTest("testFindLastEventBeforeWithNoEvents");
        testFindLastEventBeforeWithNoEvents();
        
        beginTest("testFindLastEventBeforeWithOneEvent");
        testFindLastEventBeforeWithOneEvent();

        
        beginTest("testFindLastEventBeforeWithTwoEvents");
        testFindLastEventBeforeWithTwoEvents();
        
        beginTest("testFindLastEventBeforeWithThreeEvents");
        testFindLastEventBeforeWithThreeEvents();

        beginTest("testFindLastEventBeforeWithMultipleEventsAtSameTimestamp");
        testFindLastEventBeforeWithMultipleEventsAtSameTimestamp();
        
      //testFindLastEventBefore:
      // - no events found (all events are after)
      // - no events at all
      // - one event
      //  - timestamp before event
      //  - toi
      // - multiple events at same timestamp before value
      //
    }
  
    
    
    //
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
        const std::vector<int> values{ 1, 1, 1, 3, 3, 3, 5, 5, 5, 7, 7, 7, 11};
    }
};


// Creating a static instance will automatically add the instance to the array
// returned by UnitTest::getAllTests(), so the test will be included when you call
// UnitTestRunner::runAllTests()

static MidiEventTest test;
