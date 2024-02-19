//
//  MidiEventTest.cpp
//  MuseSoundsExplorer
//
//  Created by Jeff Hagelberg on 2/2/24.
//

#include <stdio.h>
#include "../midi/MidiData.h"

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
        
        beginTest("testGetInitialPlaybackInfoWhenNoEventsBeforeTimestamp");
        testGetInitialPlaybackInfoWhenNoRelevantEventsBeforeTimestamp();
    }
    
    
    void testGetInitialPlaybackInfoWhenNoRelevantEventsBeforeTimestamp() {
        MidiData data;
        double sampleRate = 44100;
        data.setSampleRate(sampleRate);
        MuseSoundsEvent event = MuseSoundsEvent(37, 37);
        PlaybackInfo defaults;
        defaults.beatsPerMeasure = 4;
        defaults.tempo = 80.0;
        std::shared_ptr<BeatIterator> it = data.getBeatIterator(defaults);
        
        juce::UnitTest::expectEquals(it->getCurrentPlaybackInfo(),  defaults);
        expectEq(0, it->getSampleNumber());
        juce::UnitTest::expectEquals(1, it->getMeasureNumber());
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
        MuseSoundsEvent event = MuseSoundsEvent(37, 37);
        data.addEvent(event);
        std::optional<MidiEventIterator> found = data.findLastEventBefore(37);
        expect(! found.has_value());
        found = data.findLastEventBefore(5);
        
        expect(! found.has_value());
        found = data.findLastEventBefore(100);
        expect(found.has_value());
        expect(extractEvent(found) == event);
        found = data.findLastEventBefore(38);
        expect(found.has_value());
        expect(extractEvent(found) == event);
 
        
        MidiData data2;
        MuseSoundsEvent event2 = MuseSoundsEvent(0, 37);
        data2.addEvent(event2);
        expect(!data.findLastEventBefore(0).has_value());
        expect(!data.findLastEventBefore(0).has_value());
        
    }
    
    const MuseSoundsEvent & extractEvent(std::optional<MidiEventIterator> &itOpt) {
        MidiEventIterator it = *itOpt;
        std::shared_ptr<const MuseSoundsEvent> eventPtr = it->second;
        return *eventPtr;
        //return *(it->second);
    }

    void testFindLastEventBeforeWithTwoEvents() {
        MidiData data;
        MuseSoundsEvent event1 = MuseSoundsEvent(37, 37);
        data.addEvent(event1);
        
        MuseSoundsEvent event2 = MuseSoundsEvent(50, 50);
        data.addEvent(event2);
                      
                      
        expect(!data.findLastEventBefore(37).has_value());
        expect(!data.findLastEventBefore(36).has_value());
         
        std::optional<MidiEventIterator> found = data.findLastEventBefore(38);
        expect(found.has_value());
        expect(extractEvent(found) == event1);
        
        found = data.findLastEventBefore(49);
        expect(found.has_value());
        expect(extractEvent(found) == event1);
                      
        found = data.findLastEventBefore(50);
        expect(found.has_value());
        expect(extractEvent(found) == event1);
                
                      
        found = data.findLastEventBefore(51);
        expect(found.has_value());
        expect(extractEvent(found) == event2);
    }
    
    void testFindLastEventBeforeWithThreeEvents() {
        
        MidiData data;
        MuseSoundsEvent event1 = MuseSoundsEvent(37, 37);
        data.addEvent(event1);
        
        MuseSoundsEvent event2 = MuseSoundsEvent(50, 50);
        data.addEvent(event2);
        
        MuseSoundsEvent event3 = MuseSoundsEvent(61, 61);
        data.addEvent(event3);
        
        expect(!data.findLastEventBefore(37).has_value());
        expect(!data.findLastEventBefore(36).has_value());
        
        std::optional<MidiEventIterator> found = data.findLastEventBefore(49);
        expect(found.has_value());
        expect(extractEvent(found) == event1);
                      
        found = data.findLastEventBefore(50);
        expect(found.has_value());
        expect(extractEvent(found) == event1);
                
                      
        found = data.findLastEventBefore(51);
        expect(found.has_value());
        expect(extractEvent(found) == event2);
        
        found = data.findLastEventBefore(60);
        expect(found.has_value());
        expect(extractEvent(found) == event2);
        
        found = data.findLastEventBefore(61);
        expect(found.has_value());
        expect(extractEvent(found) == event2);

        
        found = data.findLastEventBefore(62);
        expect(found.has_value());
        expect(extractEvent(found) == event3);

    }
    
    void testFindLastEventBeforeWithMultipleEventsAtSameTimestamp() {
        MidiData data;
        MuseSoundsEvent event1 = MuseSoundsEvent(37, 37);
        data.addEvent(event1);
        
        MuseSoundsEvent event2 = MuseSoundsEvent(37, 50);
        data.addEvent(event2);
        
        MuseSoundsEvent event3 = MuseSoundsEvent(50, 41);
        data.addEvent(event3);
        
        
        expect(!data.findLastEventBefore(37).has_value());
        expect(!data.findLastEventBefore(36).has_value());

        std::optional<MidiEventIterator> found = data.findLastEventBefore(38);
        expect(found.has_value());
        expectEquals(found, event2);
        
        
        found = data.findLastEventBefore(49);
        expect(found.has_value());
        expectEquals(found, event2);
            
        found = data.findLastEventBefore(50);
        expect(found.has_value());
        expectEquals(found, event2);
          
            
        found = data.findLastEventBefore(51);
        expect(found.has_value());
        expectEquals(found, event3);
    }
    
    
    void expectEquals(std::optional<MidiEventIterator> optFound, MuseSoundsEvent &event) {
        MidiEventIterator found = *optFound;
        MidiEventPtr ptr = found->second;
        expect(*ptr == event);
    }
    void testFindLastEventBeforeWithManyEvents() {
        MidiData data;
        MuseSoundsEvent event1 = MuseSoundsEvent(1, 1);
        data.addEvent(event1);
        
        MuseSoundsEvent event2 = MuseSoundsEvent(1, 2);
        data.addEvent(event2);

        MuseSoundsEvent event3 = MuseSoundsEvent(1, 3);
        data.addEvent(event3);

        MuseSoundsEvent event4 = MuseSoundsEvent(3, 4);
        data.addEvent(event4);

        MuseSoundsEvent event5 = MuseSoundsEvent(3, 5);
        data.addEvent(event5);

        MuseSoundsEvent event6 = MuseSoundsEvent(3, 6);
        data.addEvent(event6);

        MuseSoundsEvent event7 = MuseSoundsEvent(5, 7);
        data.addEvent(event7);

        MuseSoundsEvent event8 = MuseSoundsEvent(5, 8);
        data.addEvent(event8);

        MuseSoundsEvent event9 = MuseSoundsEvent(5, 9);
        data.addEvent(event9);

        MuseSoundsEvent event10 = MuseSoundsEvent(7, 10);
        data.addEvent(event10);

        MuseSoundsEvent event11 = MuseSoundsEvent(7, 11);
        data.addEvent(event11);

        MuseSoundsEvent event12 = MuseSoundsEvent(7, 12);
        data.addEvent(event12);

        MuseSoundsEvent event13 = MuseSoundsEvent(11, 13);
        data.addEvent(event13);

        expect(!data.findLastEventBefore(1).has_value());
        
        std::optional<MidiEventIterator> found = data.findLastEventBefore(10);
        expect(found.has_value());
        expectEquals(found, event12);
        
        found = data.findLastEventBefore(11);
        expect(found.has_value());
        expectEquals(found,  event12);
        
        found = data.findLastEventBefore(12);
        expect(found.has_value());
        expectEquals(found, event13);
        
        found = data.findLastEventBefore(4);
        expect(found.has_value());
        expectEquals(found, event6);
        
        found = data.findLastEventBefore(5);
        expect(found.has_value());
        expectEquals(found, event6);
        
        found = data.findLastEventBefore(6);
        expect(found.has_value());
        expectEquals(found, event9);

    }
};


// Creating a static instance will automatically add the instance to the array
// returned by UnitTest::getAllTests(), so the test will be included when you call
// UnitTestRunner::runAllTests()

static MidiEventTest test;
