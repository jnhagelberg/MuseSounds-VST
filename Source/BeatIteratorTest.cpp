//
//  MidiEventTest.cpp
//  MuseSoundsExplorer
//
//  Created by Jeff Hagelberg on 2/2/24.
//

#include <stdio.h>
#include "MidiData.h"

#include <JuceHeader.h>
#include "TestUtils.h"

class BeatIteratorTest  : public juce::UnitTest
{
public:
    BeatIteratorTest()  : juce::UnitTest ("Tests for BeatIteratorTest") {}
    
    ~BeatIteratorTest() override {
        
    }
    
    void runTest() override {
        this->beginTest("testNoTempoChangesAndMeasureLengthChangesAtMeasureBoundaries");
        testNoTempoChangesAndMeasureLengthChangesAtMeasureBoundaries();
    }
    
    void testNoTempoChangesAndMeasureLengthChangesAtMeasureBoundaries() {
        MidiData data;
        double sampleRate = 44100;
        data.setSampleRate(sampleRate);


        MidiEvent event1 = createTimeSignatureEvent(0, 4);
        data.addEvent(event1);

        MidiEvent event2 = createTimeSignatureEvent(264600, 3); //start of measure 3
        data.addEvent(event2);
        
        MidiEvent event3 = createTimeSignatureEvent(463050, 6); //start of measure 5
        data.addEvent(event3);
    
        MidiEvent event4 = createTimeSignatureEvent(1058400, 4); //start of measure 8
        data.addEvent(event4);
        
        PlaybackInfo defaults;
        defaults.beatsPerMeasure = 18;
        defaults.tempo = 80;
        std::shared_ptr<BeatIterator> it = data.getBeatIterator(defaults);
        unsigned long long currentSample = 0;
        int currentMeasure = 1;
        int expectedSamplesPerBeat = static_cast<int>(sampleRate * 60.0 / defaults.tempo);
        float beatIncr = 1;
        int nMeasures = 2;
        //validate measures 1 and 2
        currentSample = validateMeasures(it, nMeasures, 4, beatIncr, currentMeasure, currentSample, expectedSamplesPerBeat, defaults.tempo);
        currentMeasure += nMeasures;
        nMeasures = 2;
        //validate measures 3 and 4
        currentSample = validateMeasures(it, nMeasures, 3, beatIncr, currentMeasure, currentSample, expectedSamplesPerBeat, defaults.tempo);

        //validate measures 5, 6, 7
        currentMeasure += nMeasures;
        nMeasures = 3;
        currentSample = validateMeasures(it, nMeasures, 6, beatIncr, currentMeasure, currentSample, expectedSamplesPerBeat, defaults.tempo);

        //validate measures 8, 9, 10
        currentMeasure += nMeasures;
        nMeasures = 3;
        currentSample = validateMeasures(it, nMeasures, 4, beatIncr, currentMeasure, currentSample, expectedSamplesPerBeat, defaults.tempo);

    }
    
    /**
     * Returns final sample number
     */
    unsigned long long validateMeasures(std::shared_ptr<BeatIterator> it, int numMeasures, int beatsPerMeasure, float beatIncr, int startMeasure, unsigned long long startSample, int expectedSamplesPerBeat, float expectedTempo) {
        unsigned long long currentSample = startSample;
        int currentMeasure = startMeasure;
        double currentBeat = 0;
        for(int measure = 0; measure < numMeasures; measure++) {
            for(int beat = 0; beat < beatsPerMeasure; beat++) {
                expectEquals(currentSample, it->getSampleNumber());
                expectEquals(currentMeasure, it->getMeasureNumber());
                expectWithinAbsoluteError(currentMeasure + currentBeat/beatsPerMeasure, it->getPreciseMeasureNumber(), .00001);
                expectWithinAbsoluteError(expectedTempo, it->getCurrentPlaybackInfo().tempo, .00001f);
                expectEquals(beatsPerMeasure, it->getCurrentPlaybackInfo().beatsPerMeasure);
                currentSample += expectedSamplesPerBeat;
                currentBeat += beatIncr;
                it->advance(beatIncr);
            }
            currentBeat=0;
            currentMeasure++;
        }
        return currentSample;
    }
    
    void testNoTempoChangesMultipleMeasureLengthChangesAtMeasureBoundary() {
        
    }
    
    void testNoTempoChangesMeasureLengthChangesBetweenBeats() {
        
    }
};


// Creating a static instance will automatically add the instance to the array
// returned by UnitTest::getAllTests(), so the test will be included when you call
// UnitTestRunner::runAllTests()

static BeatIteratorTest test;
