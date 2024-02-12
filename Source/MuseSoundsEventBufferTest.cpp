//
//  MuseSoundsEventBufferTest.cpp
//  UnitTestRunner
//
//  Created by Jeff Hagelberg on 1/4/24.
//

#include <JuceHeader.h>

#include "MuseSoundsEventBuffer.h"
class MuseSoundsEventBufferTest  : public juce::UnitTest
{
public:
    MuseSoundsEventBufferTest()  : juce::UnitTest ("Tests for MuseSoundsEventBuffer") {}
 
    void runTest() override
    {
        this->beginTest ("testAddEventsInOrder");

        testAddEventsInOrder();
        this->beginTest ("testEventsAddOutOfOrder");

        testAddEventsOutOfOrder();
 
        this->beginTest ("testRemoveRange");
        testRemoveRange();
        
        this->beginTest ("testRemoveRangeInPresenceOfMultipleValuesWithSameTimestamp");
        testRemoveRangeInPresenceOfMultipleValuesWithSameTimestamp();
        
        this->beginTest("testHandlingOfDuplicateEvents");
        testHandlingOfDuplicateEvents();
        
        this->beginTest("testRemoveThenAddEvents");
        testRemoveThenAddEvents();

    }

    void testAddEventsInOrder() {
        MuseSoundsEventBuffer buffer;
        std::shared_ptr<MuseSoundsEvent> event1Ptr =
            std::make_shared<MuseSoundsEvent>(0.0 /* time */,
                                              15.0 /* duration */,
                                              6 /* channel */,
                                              15 /* note number*/,
                                              12.0 /* velo*/);
            
        std::shared_ptr<MuseSoundsEvent> event2Ptr =
            std::make_shared<MuseSoundsEvent>(3.0 /* time */,
                                              15.0 /* duration */,
                                              6 /* channel */,
                                              16 /* note number*/,
                                              12.0 /* velo*/);
        
        std::shared_ptr<MuseSoundsEvent> event3Ptr =
            std::make_shared<MuseSoundsEvent>(27.0 /* time */,
                                              15.0 /* duration */,
                                              6 /* channel */,
                                              36 /* note number*/,
                                              12.0 /* velo*/);
        
        buffer.addEvent(event1Ptr);
        this->expectEquals(buffer.size(), 1);
        
        buffer.addEvent(event2Ptr);
        this->expectEquals(buffer.size(), 2);
        
        buffer.addEvent(event3Ptr);
        this->expectEquals(buffer.size(), 3);
        
        std::vector<std::shared_ptr<const MuseSoundsEvent>> expectedOrder = {event1Ptr, event2Ptr, event3Ptr};
        validateEventOrder(buffer, expectedOrder, false);
    }
    
    
    void testAddEventsOutOfOrder() {
        MuseSoundsEventBuffer buffer;
        
        std::shared_ptr<MuseSoundsEvent> event1Ptr =
            std::make_shared<MuseSoundsEvent>(0.0 /* time */,
                                              15.0 /* duration */,
                                              6 /* channel */,
                                              15 /* note number*/,
                                              12.0 /* velo*/);
            
        std::shared_ptr<MuseSoundsEvent> event2Ptr =
            std::make_shared<MuseSoundsEvent>(3.0 /* time */,
                                              15.0 /* duration */,
                                              6 /* channel */,
                                              16 /* note number*/,
                                              12.0 /* velo*/);
        
        std::shared_ptr<MuseSoundsEvent> event3Ptr =
            std::make_shared<MuseSoundsEvent>(27.0 /* time */,
                                              15.0 /* duration */,
                                              6 /* channel */,
                                              36 /* note number*/,
                                              12.0 /* velo*/);
        
        buffer.addEvent(event3Ptr);
        this->expectEquals(buffer.size(), 1);
        
        buffer.addEvent(event1Ptr);
        this->expectEquals(buffer.size(), 2);
        
        buffer.addEvent(event2Ptr);
        this->expectEquals(buffer.size(), 3);
        
        std::vector<std::shared_ptr<const MuseSoundsEvent>> expectedOrder = {event1Ptr, event2Ptr, event3Ptr};
        validateEventOrder(buffer, expectedOrder, false);
    }

    void validateEventOrder(MuseSoundsEventBuffer::Iterator &it, std::vector<std::shared_ptr<const MuseSoundsEvent>> &expectedOrder, bool removeEvents) {
        for(auto i = 0; i < expectedOrder.size(); i++) {
            this->expect(it.hasNext());
            std::shared_ptr<const MuseSoundsEvent> found = nullptr;

            if (removeEvents) {
               found = it.getAndRemoveNext();
            }
            else {
                found = it.getNext();
            }
            std::shared_ptr<const MuseSoundsEvent> expected = expectedOrder.at(i);
            this->expectEquals(*found, *expected);
        }
        this->expect(! it.hasNext());
    }
    
    void validateEventOrder(MuseSoundsEventBuffer &buffer, std::vector<std::shared_ptr<const MuseSoundsEvent>> &expectedOrder, bool removeEvents) {
        
        MuseSoundsEventBuffer::Iterator it = buffer.iterator();
        validateEventOrder(it, expectedOrder, removeEvents);
    }
    
    void testHandlingOfDuplicateEvents() {
        MuseSoundsEventBuffer buffer;
        
        std::shared_ptr<MuseSoundsEvent> event1Ptr =
            std::make_shared<MuseSoundsEvent>(0.0 /* time */,
                                              15.0 /* duration */,
                                              6 /* channel */,
                                              15 /* note number*/,
                                              12.0 /* velo*/);
        
        std::shared_ptr<MuseSoundsEvent> event2Ptr =
            std::make_shared<MuseSoundsEvent>(0.0 /* time */,
                                              15.0 /* duration */,
                                              6 /* channel */,
                                              15 /* note number*/,
                                              12.0 /* velo*/);
        
        buffer.addEvent(event1Ptr);
        buffer.addEvent(event2Ptr);
        
        this->expectEquals(buffer.size(), 2);
     
        std::vector<std::shared_ptr<const MuseSoundsEvent>> expectedOrder = {event1Ptr, event2Ptr};
        
        validateEventOrder(buffer, expectedOrder, false);
    }
    
    void testRemoveRangeInPresenceOfMultipleValuesWithSameTimestamp() {
        
        MuseSoundsEventBuffer buffer;
        
        std::shared_ptr<MuseSoundsEvent> event1Ptr =
            std::make_shared<MuseSoundsEvent>(0.0 /* time */,
                                              15.0 /* duration */,
                                              6 /* channel */,
                                              15 /* note number*/,
                                              12.0 /* velo*/);
        
        std::shared_ptr<MuseSoundsEvent> event2Ptr =
            std::make_shared<MuseSoundsEvent>(0.0 /* time */,
                                              15.0 /* duration */,
                                              6 /* channel */,
                                              16 /* note number*/,
                                              12.0 /* velo*/);
        
        std::shared_ptr<MuseSoundsEvent> event3Ptr =
            std::make_shared<MuseSoundsEvent>(1.0 /* time */,
                                              15.0 /* duration */,
                                              6 /* channel */,
                                              36 /* note number*/,
                                              12.0 /* velo*/);
            
        std::shared_ptr<MuseSoundsEvent> event4Ptr =
            std::make_shared<MuseSoundsEvent>(1.0 /* time */,
                                              16.0 /* duration */,
                                              6 /* channel */,
                                              36 /* note number*/,
                                              12.0 /* velo*/);
        
        std::shared_ptr<MuseSoundsEvent> event5Ptr =
            std::make_shared<MuseSoundsEvent>(2.0 /* time */,
                                              15.0 /* duration */,
                                              6 /* channel */,
                                              36 /* note number*/,
                                              12.0 /* velo*/);

        std::shared_ptr<MuseSoundsEvent> event6Ptr =
            std::make_shared<MuseSoundsEvent>(2.0 /* time */,
                                              15.0 /* duration */,
                                              6 /* channel */,
                                              37 /* note number*/,
                                              12.0 /* velo*/);
     
        buffer.addEvent(event1Ptr);
        buffer.addEvent(event2Ptr);
        buffer.addEvent(event3Ptr);
        buffer.addEvent(event4Ptr);
        buffer.addEvent(event5Ptr);
        buffer.addEvent(event6Ptr);
        
        int expectedEvents = 6;
        std::vector<std::shared_ptr<const MuseSoundsEvent>> expectedOrder = {event1Ptr, event2Ptr, event3Ptr, event4Ptr, event5Ptr, event6Ptr};
        validateEventOrder(buffer, expectedOrder, false);
   
        this->expectEquals(buffer.size(), expectedEvents);
        MuseSoundsEventBuffer::Iterator it = buffer.getEvents(0.0, 2.0);
        std::vector<std::shared_ptr<const MuseSoundsEvent>> expectedFound = {event1Ptr, event2Ptr, event3Ptr, event4Ptr};
        validateEventOrder(it, expectedFound, false);
        
        MuseSoundsEventBuffer::Iterator it2 = buffer.getEvents(0.0, 2.0);
        validateEventOrder(it2, expectedFound, false);
        
        MuseSoundsEventBuffer::Iterator it3 = buffer.getEvents(0.0, 2.0);
        validateEventOrder(it3, expectedFound, true);
        
        expectedOrder = {event5Ptr, event6Ptr};
        validateEventOrder(buffer, expectedOrder, false);

    }
  
    
    void testRemoveRange() {
        MuseSoundsEventBuffer buffer;
        
        std::shared_ptr<MuseSoundsEvent> event1Ptr =
            std::make_shared<MuseSoundsEvent>(0.0 /* time */,
                                              15.0 /* duration */,
                                              6 /* channel */,
                                              15 /* note number*/,
                                              12.0 /* velo*/);
        
        std::shared_ptr<MuseSoundsEvent> event2Ptr =
            std::make_shared<MuseSoundsEvent>(1.0 /* time */,
                                              15.0 /* duration */,
                                              6 /* channel */,
                                              16 /* note number*/,
                                              12.0 /* velo*/);
        
        std::shared_ptr<MuseSoundsEvent> event3Ptr =
            std::make_shared<MuseSoundsEvent>(2.0 /* time */,
                                              15.0 /* duration */,
                                              6 /* channel */,
                                              36 /* note number*/,
                                              12.0 /* velo*/);
        
        std::shared_ptr<MuseSoundsEvent> event4Ptr =
            std::make_shared<MuseSoundsEvent>(3.0 /* time */,
                                              15.0 /* duration */,
                                              6 /* channel */,
                                              36 /* note number*/,
                                              12.0 /* velo*/);
        
        std::shared_ptr<MuseSoundsEvent> event5Ptr =
            std::make_shared<MuseSoundsEvent>(4.0 /* time */,
                                              15.0 /* duration */,
                                              6 /* channel */,
                                              36 /* note number*/,
                                              12.0 /* velo*/);
        
        std::shared_ptr<MuseSoundsEvent> event6Ptr =
            std::make_shared<MuseSoundsEvent>(5.0 /* time */,
                                              15.0 /* duration */,
                                              6 /* channel */,
                                              36 /* note number*/,
                                              12.0 /* velo*/);
        buffer.addEvent(event1Ptr);
        buffer.addEvent(event2Ptr);
        buffer.addEvent(event3Ptr);
        buffer.addEvent(event4Ptr);
        buffer.addEvent(event5Ptr);
        buffer.addEvent(event6Ptr);
        
        
        int expectedEvents = 6;
        this->expectEquals(buffer.size(), expectedEvents);
        
        //different start /end, after all events
        {
            MuseSoundsEventBuffer::Iterator removed2 = buffer.getEvents(30.0, 31.0);
            this->expect(!removed2.hasNext());
            this->expectEquals(buffer.size(), expectedEvents);
        }
        
        //different start/end, before all event
        {
            MuseSoundsEventBuffer::Iterator removed3 = buffer.getEvents(-2.0, -1.0);
            this->expect(!removed3.hasNext());
            this->expectEquals(buffer.size(), expectedEvents);
        }
        //different start/end, between 2 events
        {
            MuseSoundsEventBuffer::Iterator removed4 = buffer.getEvents(1.5, 1.75);
            this->expect(!removed4.hasNext());
            this->expectEquals(buffer.size(), expectedEvents);
        }
        std::vector<std::shared_ptr<const MuseSoundsEvent>> expectedOrder = {event1Ptr, event2Ptr, event3Ptr, event4Ptr, event5Ptr, event6Ptr};
        validateEventOrder(buffer, expectedOrder, false);
        
        std::vector<std::shared_ptr<const MuseSoundsEvent>> expectedRemoved = {event5Ptr};
        //straddle an event
        {
            MuseSoundsEventBuffer::Iterator removed5 = buffer.getEvents(3.5, 4.5);

            validateEventOrder(buffer, expectedOrder, false);
            expectedOrder = {event1Ptr, event2Ptr, event3Ptr, event4Ptr, event6Ptr};
            validateEventOrder(removed5, expectedRemoved, true);
            expectedEvents -= expectedRemoved.size();
            validateEventOrder(buffer, expectedOrder, false);
            this->expectEquals(buffer.size(), expectedEvents);
        }
        
        //remove event using same start/end
        {
            this->expectEquals(buffer.size(), expectedEvents);
            MuseSoundsEventBuffer::Iterator removed6 = buffer.getEvents(1.0, 2.0);
            this->expectEquals(buffer.size(), expectedEvents);
            
            validateEventOrder(buffer, expectedOrder, false);
            expectedRemoved = {event2Ptr};
            expectedOrder = {event1Ptr, event3Ptr, event4Ptr, event6Ptr};
        
            validateEventOrder(removed6, expectedRemoved, true);
            validateEventOrder(buffer, expectedOrder, false);
            expectedEvents -= expectedRemoved.size();
            this->expectEquals(buffer.size(), expectedEvents);
            
        }
        {
            this->expectEquals(buffer.size(), expectedEvents);
            MuseSoundsEventBuffer::Iterator removed7 = buffer.getEvents(0.0, 3.0);
            this->expectEquals(buffer.size(), expectedEvents);
            validateEventOrder(buffer, expectedOrder, false);///
            expectedOrder = {event4Ptr, event6Ptr};
            expectedRemoved = {event1Ptr, event3Ptr};
            validateEventOrder(removed7, expectedRemoved, true);
            expectedEvents -= expectedRemoved.size();
            validateEventOrder(buffer, expectedOrder, false);
            this->expectEquals(buffer.size(), expectedEvents);
        
        }
        //test remove all
        {
            this->expectEquals(buffer.size(), expectedEvents);
            MuseSoundsEventBuffer::Iterator removed8 = buffer.getEvents(-100.0, 100.0);
            this->expectEquals(buffer.size(), expectedEvents);
            
            validateEventOrder(buffer, expectedOrder, false);
            expectedOrder = {};
            expectedRemoved = {event4Ptr, event6Ptr};
            validateEventOrder(removed8, expectedRemoved, true);
            expectedEvents -= expectedRemoved.size();
            validateEventOrder(buffer, expectedOrder, false);
            this->expectEquals(buffer.size(), expectedEvents);

        }

        //test remove from empty buffer
        {
            MuseSoundsEventBuffer::Iterator removed9 = buffer.getEvents(-100.0, 100.0);
            this->expectEquals(buffer.size(), expectedEvents);
            validateEventOrder(buffer, expectedOrder, false);
            expectedOrder = {};
            expectedRemoved = {};
            validateEventOrder(removed9, expectedRemoved, true);
            validateEventOrder(buffer, expectedOrder, false);

        }

    }
    
    void testRemoveThenAddEvents() {
        MuseSoundsEventBuffer buffer;
        
        std::shared_ptr<MuseSoundsEvent> event1aPtr =
            std::make_shared<MuseSoundsEvent>(0.0 /* time */,
                                              15.0 /* duration */,
                                              6 /* channel */,
                                              15 /* note number*/,
                                              12.0 /* velo*/);
        
        std::shared_ptr<MuseSoundsEvent> event1bPtr =
            std::make_shared<MuseSoundsEvent>(0.0 /* time */,
                                              15.0 /* duration */,
                                              6 /* channel */,
                                              16 /* note number*/,
                                              12.0 /* velo*/);
            
        std::shared_ptr<MuseSoundsEvent> event2aPtr =
            std::make_shared<MuseSoundsEvent>(1.0 /* time */,
                                              15.0 /* duration */,
                                              6 /* channel */,
                                              16 /* note number*/,
                                              12.0 /* velo*/);
        
        std::shared_ptr<MuseSoundsEvent> event2bPtr =
            std::make_shared<MuseSoundsEvent>(1.0 /* time */,
                                              15.0 /* duration */,
                                              6 /* channel */,
                                              17 /* note number*/,
                                              12.0 /* velo*/);
        
        std::shared_ptr<MuseSoundsEvent> event3Ptr =
            std::make_shared<MuseSoundsEvent>(3.0 /* time */,
                                              15.0 /* duration */,
                                              6 /* channel */,
                                              17 /* note number*/,
                                              12.0 /* velo*/);
            

        buffer.addEvent(event1aPtr);
        buffer.addEvent(event2aPtr);
        buffer.addEvent(event3Ptr);
        expectEquals(buffer.size(), 3);
        MuseSoundsEventBuffer::Iterator it = buffer.getEvents(0, 1.01);
        
        std::vector<std::shared_ptr<const MuseSoundsEvent>> expectedRemoved = {event1aPtr, event2aPtr};
        validateEventOrder(it, expectedRemoved, true);
        std::vector<std::shared_ptr<const MuseSoundsEvent>> expectedRemaining = {event3Ptr};
        validateEventOrder(buffer, expectedRemaining, false);
        
        buffer.addEvent(event1bPtr);
        buffer.addEvent(event2bPtr);
        MuseSoundsEventBuffer::Iterator it2 = buffer.getEvents(0, 1.01);
        std::vector<std::shared_ptr<const MuseSoundsEvent>> expectedRemoved2 = {event1bPtr, event2bPtr};
    
        validateEventOrder(it2, expectedRemoved2, true);
        std::vector<std::shared_ptr<const MuseSoundsEvent>> expectedRemaining2 = {event3Ptr};
        validateEventOrder(buffer, expectedRemaining2, false);
        

        
    }
};
 
// Creating a static instance will automatically add the instance to the array
// returned by UnitTest::getAllTests(), so the test will be included when you call
// UnitTestRunner::runAllTests()
static MuseSoundsEventBufferTest test;
