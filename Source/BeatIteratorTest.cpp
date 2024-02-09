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
        testNoTempoChangesTimeSignatureChangesOnBeatWithinMeasure();
        testNoTempoChangesTimeSignatureChangesWithinBeat();
        testIgnoreZeroLengthMeasuresWithConstantTempo();
        
        testNoTimeSignatureChangesAndTempChangesAtMeasureBoundaries();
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

    void testNoTempoChangesTimeSignatureChangesOnBeatWithinMeasure() {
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
    
    void testNoTempoChangesTimeSignatureChangesWithinBeat() {
        MidiData data;
        double sampleRate = 44100;
        data.setSampleRate(sampleRate);


        MidiEvent event1 = createTimeSignatureEvent(0, 4);
        data.addEvent(event1);

        MidiEvent event2 = createTimeSignatureEvent(200000, 3); //in the middle of beat 2 of measure 2
        data.addEvent(event2);
        
        MidiEvent event3 = createTimeSignatureEvent(210000, 5); //before beat finishes
        data.addEvent(event3);

        MidiEvent event4 = createTimeSignatureEvent(220000, 4); //before beat finishes
        data.addEvent(event4);

        MidiEvent event5 = createTimeSignatureEvent(352300, 6); //start of measure 6
        data.addEvent(event5);

   
        PlaybackInfo defaults;
        defaults.beatsPerMeasure = 18;
        defaults.tempo = 80;
        std::shared_ptr<BeatIterator> it = data.getBeatIterator(defaults);
        double currentSample = 0;
        int currentMeasure = 1;
        double expectedSamplesPerBeat = sampleRate * 60.0 / defaults.tempo;
        float beatIncr = 1;
        int nMeasures = 1;
        
        //validate measures 1 -- should have 4 full beats
        currentSample = validateMeasures(it, nMeasures, 4, beatIncr, currentMeasure, currentSample, expectedSamplesPerBeat, defaults.tempo);
        currentMeasure += nMeasures;
        nMeasures = 1;
        
        //validate measure 2 -- should be truncated to 3 beats.  Last beat should be shortened to 1550 samples

        currentSample = validateMeasures(it, nMeasures, 4, 3, beatIncr, currentMeasure, currentSample, expectedSamplesPerBeat, 1550, defaults.tempo);
        currentMeasure += nMeasures;
        
        //validate measure 3 - should be 10000 samples, 1 beat
        currentSample = validateMeasures(it, nMeasures, 3, 1, beatIncr, currentMeasure, currentSample, 10000, defaults.tempo);
        currentMeasure += nMeasures;

        //validate measure 4 - should be 10000 samples, 1 beat
        currentSample = validateMeasures(it, nMeasures, 5, 1, beatIncr, currentMeasure, currentSample, 10000, defaults.tempo);
        currentMeasure += nMeasures;
        
        //validate measure 5 - should be 4 full beats
        currentSample = validateMeasures(it, nMeasures, 4, beatIncr, currentMeasure, currentSample, expectedSamplesPerBeat, defaults.tempo);
        currentMeasure += nMeasures;
        
        //validate measures 6,7 should be 6 full beats
        nMeasures = 2;
        currentSample = validateMeasures(it, nMeasures, 6, beatIncr, currentMeasure, currentSample, expectedSamplesPerBeat, defaults.tempo);
        currentMeasure += nMeasures;
    }
    
    
    void testIgnoreZeroLengthMeasuresWithConstantTempo() {
        
        MidiData data;
        double sampleRate = 44100;
        data.setSampleRate(sampleRate);
        
        //zero length measure should be skipped
        MidiEvent event1a = createTimeSignatureEvent(0, 16);
        data.addEvent(event1a);
        
        
        MidiEvent event1b = createTimeSignatureEvent(0, 12);
        data.addEvent(event1b);
        
        MidiEvent event1c = createTimeSignatureEvent(0, 4);
        data.addEvent(event1c);

        
        MidiEvent event2a = createTimeSignatureEvent(200000, 17);
        data.addEvent(event2a);
        
        MidiEvent event2b = createTimeSignatureEvent(200000, 3); //in the middle of beat 2 of measure 2
        data.addEvent(event2b);
        
        MidiEvent event3a = createTimeSignatureEvent(210000, 33); //before beat finishes
        data.addEvent(event3a);

        MidiEvent event3b = createTimeSignatureEvent(210000, 5); //before beat finishes
        data.addEvent(event3b);
        
        MidiEvent event4a = createTimeSignatureEvent(220000, 8); //before beat finishes
        data.addEvent(event4a);

        MidiEvent event4b = createTimeSignatureEvent(220000, 16); //before beat finishes
        data.addEvent(event4b);
        
        MidiEvent event4c = createTimeSignatureEvent(220000, 4); //before beat finishes
        data.addEvent(event4c);
        
        MidiEvent event5a = createTimeSignatureEvent(352300, 16); //start of measure 6
        data.addEvent(event5a);
        
        MidiEvent event5b = createTimeSignatureEvent(352300, 6); //start of measure 6
        data.addEvent(event5b);
        
        PlaybackInfo defaults;
        defaults.beatsPerMeasure = 18;
        defaults.tempo = 80;
        std::shared_ptr<BeatIterator> it = data.getBeatIterator(defaults);
        double currentSample = 0;
        int currentMeasure = 1;
        double expectedSamplesPerBeat = sampleRate * 60.0 / defaults.tempo;
        float beatIncr = 1;
        int nMeasures = 1;
        
        //validate measures 1 -- should have 4 full beats
        currentSample = validateMeasures(it, nMeasures, 4, beatIncr, currentMeasure, currentSample, expectedSamplesPerBeat, defaults.tempo);
        currentMeasure += nMeasures;
        nMeasures = 1;
        
        //validate measure 2 -- should be truncated to 3 beats.  Last beat should be shortened to 1550 samples

        currentSample = validateMeasures(it, nMeasures, 4, 3, beatIncr, currentMeasure, currentSample, expectedSamplesPerBeat, 1550, defaults.tempo);
        currentMeasure += nMeasures;
        
        //validate measure 3 - should be 10000 samples, 1 beat
        currentSample = validateMeasures(it, nMeasures, 3, 1, beatIncr, currentMeasure, currentSample, 10000, defaults.tempo);
        currentMeasure += nMeasures;

        //validate measure 4 - should be 10000 samples, 1 beat
        currentSample = validateMeasures(it, nMeasures, 5, 1, beatIncr, currentMeasure, currentSample, 10000, defaults.tempo);
        currentMeasure += nMeasures;
        
        //validate measure 5 - should be 4 full beats
        currentSample = validateMeasures(it, nMeasures, 4, beatIncr, currentMeasure, currentSample, expectedSamplesPerBeat, defaults.tempo);
        currentMeasure += nMeasures;
        
        //validate measures 6,7 should be 6 full beats
        nMeasures = 2;
        currentSample = validateMeasures(it, nMeasures, 6, beatIncr, currentMeasure, currentSample, expectedSamplesPerBeat, defaults.tempo);
        currentMeasure += nMeasures;
    }
    
    testNoTimeSignatureChangesAndTempChangesAtMeasureBoundaries() {
        testNoTimeSignatureChangesAndTempChangesAtMeasureBoundaries(1);
    }
    
    void testNoTimeSignatureChangesAndTempChangesAtMeasureBoundaries(float beatIncr) {
        MidiData data;
        double sampleRate = 44100;
        data.setSampleRate(sampleRate);


        MidiEvent event1 = createTempoEvent(0, 80);
        data.addEvent(event1);

        MidiEvent event2 = createTempoEvent(264600, 120); //start of measure 3
        data.addEvent(event2);
        
        MidiEvent event3 = createTempoEvent(485100, 60); //start of measure 5
        data.addEvent(event3);
    
        MidiEvent event4 = createTempoEvent(1190700, 80); //start of measure 9
        data.addEvent(event4);
        
        PlaybackInfo defaults;
        defaults.beatsPerMeasure = 4;
        defaults.tempo = 135;
        std::shared_ptr<BeatIterator> it = data.getBeatIterator(defaults);
        double currentSample = 0;
        int currentMeasure = 1;
        float currentTempo = defaults.tempo;
        double expectedSamplesPerBeat = calculateSamplesPerBeat(beatIncr, sampleRate, currentTempo);

        
        int nMeasures = 2;
        //validate measures 1 and 2
        currentSample = validateMeasures(it, nMeasures, defaults.beatsPerMeasure, beatIncr, currentMeasure, currentSample, expectedSamplesPerBeat, currentTempo);
        
        currentTempo = 120;
        expectedSamplesPerBeat = calculateSamplesPerBeat(beatIncr, sampleRate, currentTempo);
        currentMeasure += nMeasures;
        nMeasures = 2;
        //validate measures 3 and 4
        currentSample = validateMeasures(it, nMeasures, defaults.beatsPerMeasure, beatIncr, currentMeasure, currentSample, expectedSamplesPerBeat, currentTempo);
        currentTempo = 60;
        expectedSamplesPerBeat = calculateSamplesPerBeat(beatIncr, sampleRate, currentTempo);
        //validate measures 5, 6, 7, 8
        currentMeasure += nMeasures;
        nMeasures = 4;
        currentSample = validateMeasures(it, nMeasures, defaults.beatsPerMeasure, beatIncr, currentMeasure, currentSample, expectedSamplesPerBeat, currentTempo);
        currentTempo = 80;
        expectedSamplesPerBeat = calculateSamplesPerBeat(beatIncr, sampleRate, currentTempo);

        //validate measures 9, 10
        currentMeasure += nMeasures;
        nMeasures = 2;
        currentSample = validateMeasures(it, nMeasures, defaults.beatsPerMeasure, beatIncr, currentMeasure, currentSample, expectedSamplesPerBeat, currentTempo);

    }
    
    double calculateSamplesPerBeat(float beatIncr, int sampleRate, float tempo) {
        return beatIncr * sampleRate * 60.0 / defaults.tempo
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
        
        return validateMeasures(it, numMeasures, nominalBeatsPerMeasure, effectiveBeatsPerMeasure, beatIncr, startMeasure, startSample, expectedSamplesPerBeat, expectedSamplesPerBeat, expectedTempo);
    }
    /**
     * Returns final sample number
     * nominalBeatsPerMeasure - reported beats per measure in iterator
     * effectiveBeatsPerMeasure - actual beats per measure - will be shorter if measure is truncated due to a time signature change
     */
    double validateMeasures(std::shared_ptr<BeatIterator> it, int numMeasures, int nominalBeatsPerMeasure, int effectiveBeatsPerMeasure, float beatIncr, int startMeasure, double startSample, double expectedSamplesPerBeat, double expectedLastBeatSamplesPerBeat, float expectedTempo) {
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
                if (currentBeat == effectiveBeatsPerMeasure - 1) {
                    currentSample += expectedLastBeatSamplesPerBeat;
                }
                else {
                    currentSample += expectedSamplesPerBeat;
                }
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
