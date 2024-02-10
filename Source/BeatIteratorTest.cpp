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
        testNoTimeSignatureChangesAndTempChangesOnBeatWithinMeasure();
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
    
    void testNoTimeSignatureChangesAndTempChangesAtMeasureBoundaries() {
        testNoTimeSignatureChangesAndTempChangesAtMeasureBoundaries(1);
        testNoTimeSignatureChangesAndTempChangesAtMeasureBoundaries(.5);
        testNoTimeSignatureChangesAndTempChangesAtMeasureBoundaries(.25);
    }
    
    void testNoTimeSignatureChangesAndTempChangesAtMeasureBoundaries(float beatIncr) {
        MidiData data;
        double sampleRate = 44100;
        data.setSampleRate(sampleRate);


        MidiEvent event1 = createTempoEvent(0, 80);
        data.addEvent(event1);

        MidiEvent event2 = createTempoEvent(264600, 120); //start of measure 3
        data.addEvent(event2);
        
        MidiEvent event3 = createTempoEvent(441000, 60); //start of measure 5
        data.addEvent(event3);
    
        MidiEvent event4 = createTempoEvent(1146600, 80); //start of measure 9
        data.addEvent(event4);
        
        PlaybackInfo defaults;
        defaults.beatsPerMeasure = 4;
        defaults.tempo = 135;
        std::shared_ptr<BeatIterator> it = data.getBeatIterator(defaults);
        double currentSample = 0;
        int currentMeasure = 1;
        float currentTempo = 80.0;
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
    
    
    void testNoTimeSignatureChangesAndTempChangesOnBeatWithinMeasure() {
        float beatIncr = 1.0;
        MidiData data;
        double sampleRate = 44100;
        data.setSampleRate(sampleRate);


        MidiEvent event1 = createTempoEvent(0, 80);
        data.addEvent(event1);

        MidiEvent event2 = createTempoEvent(198450, 120); //start of measure 2 beat 1
        data.addEvent(event2);
        
        MidiEvent event3 = createTempoEvent(352800, 60); //start of measure 4 beat 2
        data.addEvent(event3);
    
        MidiEvent event4 = createTempoEvent(1146600, 80); //start of measure 8 beat 4
        data.addEvent(event4);
        
        PlaybackInfo defaults;
        defaults.beatsPerMeasure = 4;
        defaults.tempo = 135;
        std::shared_ptr<BeatIterator> it = data.getBeatIterator(defaults);
        double currentSample = 0;
        int currentMeasure = 1;
        float currentTempo = 80.0;
        double expectedSamplesPerBeat = calculateSamplesPerBeat(beatIncr, sampleRate, currentTempo);
/*
        /  double validateMeasures(std::shared_ptr<BeatIterator> it, int numMeasures, int nominalBeatsPerMeasure, int effectiveBeatsPerMeasure, float beatIncr, int startMeasure, double beatInStartMeasure, double startSample, double expectedSamplesPerBeat, double expectedLastBeatSamplesPerBeat, float expectedTempo) {
  */
        
        int nMeasures = 2;
        //validate measures 1 and 2
        currentSample = validateMeasures(it, nMeasures, defaults.beatsPerMeasure, defaults.beatsPerMeasure, beatIncr, currentMeasure, currentSample, expectedSamplesPerBeat, currentTempo);
        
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
        return beatIncr * sampleRate * 60.0 / tempo;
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
    
    double validateMeasures(std::shared_ptr<BeatIterator> it, int numMeasures, int nominalBeatsPerMeasure, int effectiveBeatsPerMeasure, float beatIncr, int startMeasure, double startSample, double expectedSamplesPerBeat, double expectedLastBeatSamplesPerBeat, float expectedTempo) {

        ValidateMeasureOptions* options = ValidateMeasureOptions::create()
            ->withNumMeasures(numMeasures)
            ->withBeatsPerMeasure(nominalBeatsPerMeasure)
            ->withEffectiveBeatsPerMeasure(effectiveBeatsPerMeasure)
            ->withBeatIncrement(beatIncr)
            ->withStartMeasure(startMeasure)
            ->withExpectedSamplesPerBeat(expectedSamplesPerBeat)
            ->withExpectedSamplesInLastBeat(expectedLastBeatSamplesPerBeat)
            ->withExpectedTempo(expectedTempo);
           return validateMeasures(it, *options);
    }
    
    class ValidateMeasureOptions {
    private:
        int numMeasures;
        std::optional<int> effectiveBeatsPerMeasure;
        int nominalBeatsPerMeasure;
        int startMeasure;
        double beatInStartMeasure = 0;
        double startSample;
        double expectedSamplesPerBeat;
        std::optional<double> expectedLastBeatSamplesPerBeat;
        float expectedTempo;
        float beatIncr;


    public:
        
        static std::shared_ptr<ValidateMeasureOptions> create() {
            return std::make_shared<ValidateMeasureOptions>();
        }
        ValidateMeasureOptions * withNumMeasures(int measures) {
            this->numMeasures = measures;
            return this;
        }
        
        ValidateMeasureOptions * withBeatIncrement(float beatIncr) {
            this->beatIncr = beatIncr;
            return this;
        }
        
        ValidateMeasureOptions * withBeatsPerMeasure(int beatsPerMeasure) {
            this->nominalBeatsPerMeasure = beatsPerMeasure;
            return this;
        }
        
        ValidateMeasureOptions * withEffectiveBeatsPerMeasure(int beatsPerMeasure) {
            this->effectiveBeatsPerMeasure = beatsPerMeasure;
            return this;
        }
        
        ValidateMeasureOptions * withInitialBeatInStartMeasure(double beat) {
            this->beatInStartMeasure = beat;
            return this;
        }
        
        ValidateMeasureOptions * withExpectedSamplesPerBeat(double samplesPerBeat) {
            this->expectedSamplesPerBeat = samplesPerBeat;
            return this;
        }
        
        ValidateMeasureOptions * withStartSample(double startSample) {
            this->startSample = startSample;
            return this;
        }
        
        ValidateMeasureOptions * withStartMeasure(int startMeasure) {
            this->startMeasure = startMeasure;
            return this;
        }
        
        ValidateMeasureOptions * withExpectedSamplesInLastBeat(double expectedSamplesInLastBeat) {
            this->expectedLastBeatSamplesPerBeat = expectedSamplesInLastBeat;
            return this;
        }
        
        ValidateMeasureOptions * withExpectedTempo(float expectedTempo) {
            this->expectedTempo = expectedTempo;
            return this;
        }
 
        float getBeatIncrement() {
            return beatIncr;
        }
        
        double getStartSample() {
            return startSample;
        }
        
        double getInitialBeatInStartMeasure() {
            return beatInStartMeasure;
        }
        
        int getNumMeasures() {
            return numMeasures;
        }
        
        int getNominalBeatsPerMeasure() {
            return nominalBeatsPerMeasure;
        }
        double getExpectedSamplesInLastBeat() {
            if(expectedLastBeatSamplesPerBeat.has_value()) {
                return *expectedLastBeatSamplesPerBeat;
            }
            return expectedSamplesPerBeat;
        }
        
        double getExpectedSamplesPerBeat() {
            return expectedSamplesPerBeat;
        }
        
        int getEffectiveBeatsPerMeasure() {
            if (effectiveBeatsPerMeasure.has_value()) {
                return *effectiveBeatsPerMeasure;
            }
            return nominalBeatsPerMeasure;
        }
        
        int getStartMeasure() {
            return startMeasure;
        }
        
        float getExpectedTempo() {
            return expectedTempo;
        }
        
    };
    
//    double validateMeasures(std::shared_ptr<BeatIterator> it, int numMeasures, int nominalBeatsPerMeasure, int effectiveBeatsPerMeasure, float beatIncr, int startMeasure, double beatInStartMeasure, double startSample, double expectedSamplesPerBeat, double expectedLastBeatSamplesPerBeat, float expectedTempo) {
//        ValidateMeasureOptions* options = ValidateMeasureOptions::create()
//            ->withNumMeasures(numMeasures)
//            ->withBeatsPerMeasure(nominalBeatsPerMeasure)
//            ->withEffectiveBeatsPerMeasure(effectiveBeatsPerMeasure)
//            ->withBeatIncrement(beatIncr)
//            ->withStartMeasure(startMeasure)
//            ->withExpectedSamplesPerBeat(expectedSamplesPerBeat)
//            ->withExpectedSamplesInLastBeat(expectedLastBeatSamplesPerBeat)
//            ->withExpectedTempo(expectedTempo);
//        return validateMeasures(it, *options);
//    }

    
    /**
     * Returns final sample number
     * nominalBeatsPerMeasure - reported beats per measure in iterator
     * effectiveBeatsPerMeasure - actual beats per measure - will be shorter if measure is truncated due to a time signature change
     */
    double validateMeasures(std::shared_ptr<BeatIterator> it, ValidateMeasureOptions & options) {
        double currentSample = options.getStartSample();
        int currentMeasure = options.getStartMeasure();
        double currentBeat = options.getInitialBeatInStartMeasure();
        int effectiveBeatsPerMeasure = options.getEffectiveBeatsPerMeasure() / options.getBeatIncrement();;
        for(int measure = 0; measure < options.getNumMeasures(); measure++) {
            for(int beat = 0; beat < effectiveBeatsPerMeasure; beat++) {
                expectEquals(static_cast<unsigned long long>(currentSample), it->getSampleNumber());
                expectEquals(currentMeasure, it->getMeasureNumber());
                expectWithinAbsoluteError(currentMeasure + currentBeat/options.getNominalBeatsPerMeasure(), it->getPreciseMeasureNumber(), .00001);
                expectWithinAbsoluteError(options.getExpectedTempo(), it->getCurrentPlaybackInfo().tempo, .00001f);
                expectEquals(options.getNominalBeatsPerMeasure(), it->getCurrentPlaybackInfo().beatsPerMeasure);
                if (currentBeat == options.getEffectiveBeatsPerMeasure() - 1) {
                    currentSample += options.getExpectedSamplesInLastBeat();
                }
                else {
                    currentSample += options.getExpectedSamplesPerBeat();
                }
                currentBeat += options.getBeatIncrement();
                
                it->advance(options.getBeatIncrement());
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
