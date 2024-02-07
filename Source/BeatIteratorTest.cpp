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
        testNoTempoChangesTimeSignatureChangesOnceWithinMeasure();
    }
    
    void testNoTempoChangesAndMeasureLengthChangesAtMeasureBoundaries() {
        testNoTempoChangesAndMeasureLengthChangesAtMeasureBoundaries(1);
        testNoTempoChangesAndMeasureLengthChangesAtMeasureBoundaries(.5);
        testNoTempoChangesAndMeasureLengthChangesAtMeasureBoundaries(.25);
    }
    
    void testNoTempoChangesAndMeasureLengthChangesAtMeasureBoundaries(float beatIncr) {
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
        double currentSample = 0;
        int currentMeasure = 1;
        double expectedSamplesPerBeat = beatIncr * sampleRate * 60.0 / defaults.tempo;
        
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

    void testNoTempoChangesTimeSignatureChangesOnceWithinMeasure() {
        MidiData data;
        double sampleRate = 44100;
        data.setSampleRate(sampleRate);


        MidiEvent event1 = createTimeSignatureEvent(0, 4);
        data.addEvent(event1);

        MidiEvent event2 = createTimeSignatureEvent(264600, 3); //start of measure 3
        data.addEvent(event2);
        
        MidiEvent event3 = createTimeSignatureEvent(429975, 6); //start of beat 4 of measure 3
        data.addEvent(event3);
    
   
        PlaybackInfo defaults;
        defaults.beatsPerMeasure = 18;
        defaults.tempo = 80;
        std::shared_ptr<BeatIterator> it = data.getBeatIterator(defaults);
        double currentSample = 0;
        int currentMeasure = 1;
        int expectedSamplesPerBeat = static_cast<int>(sampleRate * 60.0 / defaults.tempo);
        float beatIncr = 1;
        int nMeasures = 2;
        //validate measures 1 and 2
        currentSample = validateMeasures(it, nMeasures, 4, beatIncr, currentMeasure, currentSample, expectedSamplesPerBeat, defaults.tempo);
        currentMeasure += nMeasures;
        nMeasures = 1;
        //validate measure 3 -- should be a full 3 beat measure

        currentSample = validateMeasures(it, nMeasures, 3, beatIncr, currentMeasure, currentSample, expectedSamplesPerBeat, defaults.tempo);
        currentMeasure += nMeasures;
        
        //validate measure 4 -- should only have 2 beats since it was truncated
        currentSample = validateMeasures(it, nMeasures, 3, 2, beatIncr, currentMeasure, currentSample, expectedSamplesPerBeat, defaults.tempo);
        currentMeasure += nMeasures;
        
        //validate measures 5, 6
        nMeasures = 2;
        currentSample = validateMeasures(it, nMeasures, 6, beatIncr, currentMeasure, currentSample, expectedSamplesPerBeat, defaults.tempo);


    }
    
    /**
     * Returns final sample number
     */
    double validateMeasures(std::shared_ptr<BeatIterator> it, int numMeasures, int beatsPerMeasure, float beatIncr, int startMeasure, double startSample, double expectedSamplesPerBeat, float expectedTempo) {
        return validateMeasures(it, numMeasures, beatsPerMeasure, beatsPerMeasure, beatIncr, startMeasure, startSample, expectedSamplesPerBeat, expectedTempo);
    }
    
    /**
     * Returns final sample number
     * nominalBeatsPerMeasure - reported beats per measure in iterator
     * effectiveBeatsPerMeasure - actual beats per measure - will be shorter if measure is truncated due to a time signature change
     */
    double validateMeasures(std::shared_ptr<BeatIterator> it, int numMeasures, int nominalBeatsPerMeasure, int effectiveBeatsPerMeasure, float beatIncr, int startMeasure, double startSample, double expectedSamplesPerBeat, float expectedTempo) {
        double currentSample = startSample;
        int currentMeasure = startMeasure;
        double currentBeat = 0;
        effectiveBeatsPerMeasure = effectiveBeatsPerMeasure / beatIncr;
        for(int measure = 0; measure < numMeasures; measure++) {
            for(int beat = 0; beat < effectiveBeatsPerMeasure; beat++) {
                expectEquals(static_cast<unsigned long long>(currentSample), it->getSampleNumber());
                expectEquals(currentMeasure, it->getMeasureNumber());
                expectWithinAbsoluteError(currentMeasure + currentBeat/nominalBeatsPerMeasure, it->getPreciseMeasureNumber(), .00001);
                expectWithinAbsoluteError(expectedTempo, it->getCurrentPlaybackInfo().tempo, .00001f);
                expectEquals(nominalBeatsPerMeasure, it->getCurrentPlaybackInfo().beatsPerMeasure);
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
