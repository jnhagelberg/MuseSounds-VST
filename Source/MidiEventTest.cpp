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
        expect(data.findLastEventBefore(5) == data.cend());
        expect(data.findLastEventBefore(0) == data.cend());
        expect(data.findLastEventBefore(17) == data.cend());
    }
    
    void testFindLastEventBeforeWithOneEvent() {
        MidiData data;
        MidiEvent event = MidiEvent(37, 37);
        data.addEvent(event);
        EventIterator found = data.findLastEventBefore(37);
        expect(found == data.cend());
        found = data.findLastEventBefore(5);
        
        expect(found == data.cend());
        found = data.findLastEventBefore(100);
        expect(*found == event);
        found = data.findLastEventBefore(38);
        expect(*found == event);
 
        
        MidiData data2;
        MidiEvent event2 = MidiEvent(0, 37);
        data2.addEvent(event2);
        
        //test returns last event
        
        
    }
    
    void testFindLastEventBeforeWithTwoEvents() {
        
    }
    void testFindLastEventBeforeWithThreeEvents() {
        
    }
    
    void testFindLastEventBeforeWithManyEvents() {
        
    }
};


// Creating a static instance will automatically add the instance to the array
// returned by UnitTest::getAllTests(), so the test will be included when you call
// UnitTestRunner::runAllTests()

static MidiEventTest test;
