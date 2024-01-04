//
//  MuseSoundsEventGeneratorTest.cpp
//  UnitTestRunner
//
//  Created by Jeff Hagelberg on 1/6/24.
//

#include <JuceHeader.h>

#include "MuseSoundsEventGenerator.h"
class MuseSoundsEventGeneratorTest  : public juce::UnitTest
{
public:
    MuseSoundsEventGeneratorTest()  : juce::UnitTest ("Tests for MuseSoundsEventGenerator") {}
 
    void runTest() override
    {
        this->beginTest ("testCanProcessEvent");
        testCanProcessEvent();

        this->beginTest ("testNoteOnWithZeroVelocity");
        testNoteOnWithZeroVelocity();
        
    }
    
    //should be trated as note off
    void testNoteOnWithZeroVelocity() {
        
    }
    void testCanProcessEvent() {
        //juce::MidiMessage noteOnMessage = MidiMessage::noteOn (midiChannel, midiNoteNumber, velocity);
        //expect(<#bool testResult#>)
        // juce::MidiMessage notOffMessage = MidiMessage::noteOff (midiChannel, midiNoteNumber),
    }
};
 
// Creating a static instance will automatically add the instance to the array
// returned by UnitTest::getAllTests(), so the test will be included when you call
// UnitTestRunner::runAllTests()
static MuseSoundsEventGeneratorTest test;

