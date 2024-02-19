//
//  BeatIteratorAdvanceStrategyTest.cpp
//  UnitTestRunner
//
//  Created by Jeff Hagelberg on 2/17/24.
//

#include <JuceHeader.h>
#include <stdio.h>
#include "../midi/BeatIteratorAdvanceStrategy.h"

class BeatIteratorAdvanceStrategyTest  : public juce::UnitTest
{
public:
    BeatIteratorAdvanceStrategyTest()  : juce::UnitTest ("Tests for BeatIteratorAdvanceStrategyTest") {}
    
    ~BeatIteratorAdvanceStrategyTest() override {
    }
    
    void runTest() override {
        
        //AdvanceUsingBeatsStrategy
        //test getRemainingSamples with different permutations
        
        this->beginTest("testGetRemainingSamplesInAdvanceUsingBeatsStrategy");
        testGetRemainingSamplesInAdvanceUsingBeatsStrategy();
        
        //given some initial state: test recordSamplesProcessed with different permutations.  Verify with getter

        this->beginTest("testRecordSamplesProcessedInAdvanceUsingBeatsStrategy");
        testRecordSamplesProcessedInAdvanceUsingBeatsStrategy();
        
        this->beginTest("testEndCurrentBeatInAdvanceUsingBeatsStrategy");
        testEndCurrentBeatInAdvanceUsingBeatsStrategy();
        
        this->beginTest("testAdvanceToAndPastEndUsingBeatsStrategy");
        testAdvanceToAndPastEndUsingBeatsStrategy();
        

        //AdvanceUsingQuarterNoteStrategy
        
        this->beginTest("testGetRemainingSamplesInAdvanceUsingQuarterNotesStrategy");
        testGetRemainingSamplesInAdvanceUsingQuarterNotesStrategy();
        
        this->beginTest("testRecordSamplesProcessedInAdvanceUsingQuarterNotesSStrategy");
        testRecordSamplesProcessedInAdvanceUsingQuarterNotesStrategy();
        
        this->beginTest("testEndCurrentBeatInAdvanceUsinQuarterNotesStrategy");
        testEndCurrentBeatInAdvanceUsingQuarterNotesStrategyIn44Time(); //test using 4/4 and 6/8 time signatures
        testEndCurrentBeatInAdvanceUsingQuarterNotesStrategyIn68Time();
        
        this->beginTest("testAdvanceToAndPastEndUsingQuarterNotesStrategy");
        testAdvanceToAndPastEndUsingQuarterNotesStrategy();
        
        //AdvanceUsingSamplesStrategy
        
        this->beginTest("testGetRemainingSamplesInAdvanceUsingSamplesStrategy");
        testGetRemainingSamplesInAdvanceUsingSamplesStrategy();
        
        
        this->beginTest("testRecordSamplesProcessedInAdvanceUsingSamplestrategy");
        testRecordSamplesProcessedInAdvanceUsingSamplesStrategy();
        
        this->beginTest("testAdvanceToAndPastEndUsingSamplesStrategy");
        testAdvanceToAndPastEndUsingSamplesStrategy();
    }
    
    void testGetRemainingSamplesInAdvanceUsingBeatsStrategy() {
        double sampleRate = 44100;
        PlaybackInfo info;
        info.beatsPerMeasure = 4;
        info.subdivisionQuantifier = 4;
        info.tempo = 120;
        AdvanceUsingBeatsStrategy strategy(1.0);
        
        //test getters with different permutations of parameters
        //sample ratee, tempo, beats per measure,
        
        double remainingSamples = strategy.getRemainingSamples(sampleRate, info);
        expectWithinAbsoluteError(remainingSamples, 22050.0, .00001);
        
        //change beates per measure.  Nothing should change
        info.beatsPerMeasure = 6;
        remainingSamples = strategy.getRemainingSamples(sampleRate, info);
        expectWithinAbsoluteError(remainingSamples, 22050.0, .00001);
        
        //chage subdivision quantifier.  Nothing should change
        info.subdivisionQuantifier = 8;
        remainingSamples = strategy.getRemainingSamples(sampleRate, info);
        expectWithinAbsoluteError(remainingSamples, 22050.0, .00001);
        
        //change tempo.  Expect change.  Expected number of samples should double
        info.tempo = 60;
        remainingSamples = strategy.getRemainingSamples(sampleRate, info);
        expectWithinAbsoluteError(remainingSamples, 44100.0, .00001);
        
        //change sample rate.  Expect change
        sampleRate = 48000;
        remainingSamples = strategy.getRemainingSamples(sampleRate, info);
        expectWithinAbsoluteError(remainingSamples, 48000.0, .00001);
    }
    
    void testGetRemainingSamplesInAdvanceUsingQuarterNotesStrategy() {
        double sampleRate = 44100;
        PlaybackInfo info;
        info.beatsPerMeasure = 4;
        info.subdivisionQuantifier = 4;
        info.tempo = 120;
        AdvanceUsingQuarterNoteStrategy strategy(1.0);
        
        //test getters with different permutations of parameters
        //sample ratee, tempo, beats per measure,
        
        double remainingSamples = strategy.getRemainingSamples(sampleRate, info);
        expectWithinAbsoluteError(remainingSamples, 22050.0, .00001);
        
        //change beats per measure.  Nothing should change
        info.beatsPerMeasure = 6;
        remainingSamples = strategy.getRemainingSamples(sampleRate, info);
        expectWithinAbsoluteError(remainingSamples, 22050.0, .00001);
        
        //chage subdivision quantifier.
        info.subdivisionQuantifier = 8;
        remainingSamples = strategy.getRemainingSamples(sampleRate, info);
        expectWithinAbsoluteError(remainingSamples, 11025.0, .00001);
        
        //change tempo.  Expect change.  Expected number of samples should double
        info.tempo = 60;
        remainingSamples = strategy.getRemainingSamples(sampleRate, info);
        expectWithinAbsoluteError(remainingSamples, 22050.0, .00001);
        
        //change sample rate.  Expect change
        sampleRate = 48000;
        remainingSamples = strategy.getRemainingSamples(sampleRate, info);
        expectWithinAbsoluteError(remainingSamples, 24000.0, .00001);
    }
    
    void testGetRemainingSamplesInAdvanceUsingSamplesStrategy() {
        double sampleRate = 44100;
        PlaybackInfo info;
        info.beatsPerMeasure = 4;
        info.subdivisionQuantifier = 4;
        info.tempo = 120;
        AdvanceUsingSamplesStrategy strategy(10000.0);
        
        //test getters with different permutations of parameters
        //sample ratee, tempo, beats per measure,
        
        double remainingSamples = strategy.getRemainingSamples(sampleRate, info);
        expectWithinAbsoluteError(remainingSamples, 10000.0, .00001);
        
        //change beats per measure.  Nothing should change
        info.beatsPerMeasure = 6;
        remainingSamples = strategy.getRemainingSamples(sampleRate, info);
        expectWithinAbsoluteError(remainingSamples, 10000.0, .00001);
        
        //chage subdivision quantifier.  Nothing should change
        info.subdivisionQuantifier = 8;
        remainingSamples = strategy.getRemainingSamples(sampleRate, info);
        expectWithinAbsoluteError(remainingSamples, 10000.0, .00001);
        
        //change tempo.  Expect no change
        info.tempo = 60;
        remainingSamples = strategy.getRemainingSamples(sampleRate, info);
        expectWithinAbsoluteError(remainingSamples, 10000.0, .00001);
        
        //change sample rate.  Expect no change
        sampleRate = 48000;
        remainingSamples = strategy.getRemainingSamples(sampleRate, info);
        expectWithinAbsoluteError(remainingSamples, 10000.0, .00001);
    }
    
    
    void testRecordSamplesProcessedInAdvanceUsingBeatsStrategy() {
        double sampleRate = 44100;
        
        double origSampleRate = 44100;
        PlaybackInfo origInfo;
        origInfo.beatsPerMeasure = 4;
        origInfo.tempo = 120;
        origInfo.subdivisionQuantifier = 4;
        
        PlaybackInfo info;
        info.beatsPerMeasure = 4;
        info.subdivisionQuantifier = 4;
        info.tempo = 120;
        
        AdvanceUsingBeatsStrategy strategy(1.0);
        double samplesToProcess = 1000.0;
        strategy.recordSamplesProcessed(samplesToProcess, sampleRate, info);
        double remainingSamples = strategy.getRemainingSamples(origSampleRate, origInfo);
        expectWithinAbsoluteError(remainingSamples, 21050.0, .00001);
        
        //change sample rate
        strategy = AdvanceUsingBeatsStrategy(1.0);
        sampleRate = 48000;
        strategy.recordSamplesProcessed(samplesToProcess, sampleRate, info);
        remainingSamples = strategy.getRemainingSamples(origSampleRate, origInfo);
        expectWithinAbsoluteError(remainingSamples, 21131.25, .00001);
        sampleRate = origSampleRate;
        
        //change tempo
        strategy = AdvanceUsingBeatsStrategy(1.0);
        info.tempo = 60.0;
        strategy.recordSamplesProcessed(samplesToProcess, sampleRate, info);
        remainingSamples = strategy.getRemainingSamples(origSampleRate, origInfo);
        expectWithinAbsoluteError(remainingSamples, 21550.0, .00001);
        info = origInfo;
        
        //change beats per measure
        strategy = AdvanceUsingBeatsStrategy(1.0);
        info.beatsPerMeasure = 6;
        strategy.recordSamplesProcessed(samplesToProcess, sampleRate, info);
        remainingSamples = strategy.getRemainingSamples(origSampleRate, origInfo);
        expectWithinAbsoluteError(remainingSamples, 21050.0, .00001);
        info = origInfo;
        
        //change subdivision quantifier
        strategy = AdvanceUsingBeatsStrategy(1.0);
        info.subdivisionQuantifier = 8;
        strategy.recordSamplesProcessed(samplesToProcess, sampleRate, info);
        remainingSamples = strategy.getRemainingSamples(origSampleRate, origInfo);
        expectWithinAbsoluteError(remainingSamples, 21050.0, .00001);
        
    }
    
    void testRecordSamplesProcessedInAdvanceUsingQuarterNotesStrategy() {
        double sampleRate = 44100;
        
        double origSampleRate = 44100;
        PlaybackInfo origInfo;
        origInfo.beatsPerMeasure = 4;
        origInfo.tempo = 120;
        origInfo.subdivisionQuantifier = 4;
        
        PlaybackInfo info;
        info.beatsPerMeasure = 4;
        info.subdivisionQuantifier = 4;
        info.tempo = 120;
        
        AdvanceUsingQuarterNoteStrategy strategy(1.0);
        double samplesToProcess = 1000.0;
        strategy.recordSamplesProcessed(samplesToProcess, sampleRate, info);
        double remainingSamples = strategy.getRemainingSamples(origSampleRate, origInfo);
        expectWithinAbsoluteError(remainingSamples, 21050.0, .00001);
        
        //change sample rate
        strategy = AdvanceUsingQuarterNoteStrategy(1.0);
        sampleRate = 48000;
        strategy.recordSamplesProcessed(samplesToProcess, sampleRate, info);
        remainingSamples = strategy.getRemainingSamples(origSampleRate, origInfo);
        expectWithinAbsoluteError(remainingSamples, 21131.25, .00001);
        sampleRate = origSampleRate;
        
        //change tempo
        strategy = AdvanceUsingQuarterNoteStrategy(1.0);
        info.tempo = 60.0;
        strategy.recordSamplesProcessed(samplesToProcess, sampleRate, info);
        remainingSamples = strategy.getRemainingSamples(origSampleRate, origInfo);
        expectWithinAbsoluteError(remainingSamples, 21550.0, .00001);
        info = origInfo;
        
        //change beats per measure
        strategy = AdvanceUsingQuarterNoteStrategy(1.0);
        info.beatsPerMeasure = 6;
        strategy.recordSamplesProcessed(samplesToProcess, sampleRate, info);
        remainingSamples = strategy.getRemainingSamples(origSampleRate, origInfo);
        expectWithinAbsoluteError(remainingSamples, 21050.0, .00001);
        info = origInfo;
        
        //change subdivision quantifier
        strategy = AdvanceUsingQuarterNoteStrategy(1.0);
        info.subdivisionQuantifier = 8;
        strategy.recordSamplesProcessed(samplesToProcess, sampleRate, info);
        remainingSamples = strategy.getRemainingSamples(origSampleRate, origInfo);
        expectWithinAbsoluteError(remainingSamples, 20050.0, .00001);
    }
    
    void testEndCurrentBeatInAdvanceUsingBeatsStrategy() {
        
        double sampleRate = 44100;

        PlaybackInfo info;
        info.beatsPerMeasure = 4;
        info.subdivisionQuantifier = 4;
        info.tempo = 120;

        
        //test with 5.6 remaining beats
        AdvanceUsingBeatsStrategy strategy(5.6);
        double remainingSamples = strategy.getRemainingSamples(sampleRate, info);
        expectWithinAbsoluteError(remainingSamples, 123480.0, .00001);
        
        strategy.endCurrentBeat(info);
        remainingSamples = strategy.getRemainingSamples(sampleRate, info);
        expectWithinAbsoluteError(remainingSamples, 110250.0, .00001);
        
        //test with 5.5 remaining beats
        strategy = AdvanceUsingBeatsStrategy(5.5);
        strategy.endCurrentBeat(info);
        remainingSamples = strategy.getRemainingSamples(sampleRate, info);
        expectWithinAbsoluteError(remainingSamples, 110250.0, .00001);
        
        //test with 5.4 remaining beats
        strategy = AdvanceUsingBeatsStrategy(5.4);
        strategy.endCurrentBeat(info);
        remainingSamples = strategy.getRemainingSamples(sampleRate, info);
        expectWithinAbsoluteError(remainingSamples, 110250.0, .00001);
        
        //test with 5.0 remaining beats
        strategy = AdvanceUsingBeatsStrategy(5.0);
        strategy.endCurrentBeat(info);
        remainingSamples = strategy.getRemainingSamples(sampleRate, info);
        expectWithinAbsoluteError(remainingSamples, 110250.0, .00001);
        
        //test with 4.9 remaining beats
        strategy = AdvanceUsingBeatsStrategy(4.9);
        strategy.endCurrentBeat(info);
        remainingSamples = strategy.getRemainingSamples(sampleRate, info);
        expectWithinAbsoluteError(remainingSamples, 88200.0, .00001);
        
    }
    
    
    void testEndCurrentBeatInAdvanceUsingQuarterNotesStrategyIn44Time() {
        double sampleRate = 44100;

        PlaybackInfo info;
        info.beatsPerMeasure = 4;
        info.subdivisionQuantifier = 4;
        info.tempo = 120;

        
        //test with 5.6 remaining beats
        AdvanceUsingQuarterNoteStrategy strategy(5.6);
        double remainingSamples = strategy.getRemainingSamples(sampleRate, info);
        expectWithinAbsoluteError(remainingSamples, 123480.0, .00001);
        
        strategy.endCurrentBeat(info);
        remainingSamples = strategy.getRemainingSamples(sampleRate, info);
        expectWithinAbsoluteError(remainingSamples, 110250.0, .00001);
        
        //test with 5.5 remaining beats
        strategy = AdvanceUsingQuarterNoteStrategy(5.5);
        strategy.endCurrentBeat(info);
        remainingSamples = strategy.getRemainingSamples(sampleRate, info);
        expectWithinAbsoluteError(remainingSamples, 110250.0, .00001);
        
        //test with 5.4 remaining beats
        strategy = AdvanceUsingQuarterNoteStrategy(5.4);
        strategy.endCurrentBeat(info);
        remainingSamples = strategy.getRemainingSamples(sampleRate, info);
        expectWithinAbsoluteError(remainingSamples, 110250.0, .00001);
        
        //test with 5.0 remaining beats
        strategy = AdvanceUsingQuarterNoteStrategy(5.0);
        strategy.endCurrentBeat(info);
        remainingSamples = strategy.getRemainingSamples(sampleRate, info);
        expectWithinAbsoluteError(remainingSamples, 110250.0, .00001);
        
        //test with 4.9 remaining beats
        strategy = AdvanceUsingQuarterNoteStrategy(4.9);
        strategy.endCurrentBeat(info);
        remainingSamples = strategy.getRemainingSamples(sampleRate, info);
        expectWithinAbsoluteError(remainingSamples, 88200.0, .00001);
    }
    
    void testEndCurrentBeatInAdvanceUsingQuarterNotesStrategyIn68Time() {
        double sampleRate = 44100;

        PlaybackInfo info;
        info.beatsPerMeasure = 6;
        info.subdivisionQuantifier = 8;
        info.tempo = 120;

        
        //test with 5.6 remaining beats
        AdvanceUsingQuarterNoteStrategy strategy(5.6*2.0);
        double remainingSamples = strategy.getRemainingSamples(sampleRate, info);
        expectWithinAbsoluteError(remainingSamples, 123480.0, .00001);
        
        strategy.endCurrentBeat(info);
        remainingSamples = strategy.getRemainingSamples(sampleRate, info);
        expectWithinAbsoluteError(remainingSamples, 110250.0, .00001);
        
        //test with 5.5 remaining beats
        strategy = AdvanceUsingQuarterNoteStrategy(5.5*2.0);
        strategy.endCurrentBeat(info);
        remainingSamples = strategy.getRemainingSamples(sampleRate, info);
        expectWithinAbsoluteError(remainingSamples, 110250.0, .00001);
        
        //test with 5.4 remaining beats
        strategy = AdvanceUsingQuarterNoteStrategy(5.4*2.0);
        strategy.endCurrentBeat(info);
        remainingSamples = strategy.getRemainingSamples(sampleRate, info);
        expectWithinAbsoluteError(remainingSamples, 110250.0, .00001);
        
        //test with 5.0 remaining beats
        strategy = AdvanceUsingQuarterNoteStrategy(5.0*2.0);
        strategy.endCurrentBeat(info);
        remainingSamples = strategy.getRemainingSamples(sampleRate, info);
        expectWithinAbsoluteError(remainingSamples, 110250.0, .00001);
        
        //test with 4.9 remaining beats
        strategy = AdvanceUsingQuarterNoteStrategy(4.9*2.0);
        strategy.endCurrentBeat(info);
        remainingSamples = strategy.getRemainingSamples(sampleRate, info);
        expectWithinAbsoluteError(remainingSamples, 88200.0, .00001);
    }
    
    void testRecordSamplesProcessedInAdvanceUsingSamplesStrategy() {
        double sampleRate = 44100;
        
        double origSampleRate = 44100;
        PlaybackInfo origInfo;
        origInfo.beatsPerMeasure = 4;
        origInfo.tempo = 120;
        origInfo.subdivisionQuantifier = 4;
        
        PlaybackInfo info;
        info.beatsPerMeasure = 4;
        info.subdivisionQuantifier = 4;
        info.tempo = 120;
        
        double initialSamples = 100000.0;
        
        AdvanceUsingSamplesStrategy strategy(initialSamples);
        double samplesToProcess = 1000.0;
        strategy.recordSamplesProcessed(samplesToProcess, sampleRate, info);
        double remainingSamples = strategy.getRemainingSamples(origSampleRate, origInfo);
        expectWithinAbsoluteError(remainingSamples, 99000.0, .00001);
        
        //change sample rate
        strategy = AdvanceUsingSamplesStrategy(initialSamples);
        sampleRate = 48000;
        strategy.recordSamplesProcessed(samplesToProcess, sampleRate, info);
        remainingSamples = strategy.getRemainingSamples(origSampleRate, origInfo);
        expectWithinAbsoluteError(remainingSamples, 99000.0, .00001);
        sampleRate = origSampleRate;
        
        //change tempo
        strategy = AdvanceUsingSamplesStrategy(initialSamples);
        info.tempo = 60.0;
        strategy.recordSamplesProcessed(samplesToProcess, sampleRate, info);
        remainingSamples = strategy.getRemainingSamples(origSampleRate, origInfo);
        expectWithinAbsoluteError(remainingSamples, 99000.0, .00001);
        info = origInfo;
        
        //change beats per measure
        strategy = AdvanceUsingSamplesStrategy(initialSamples);
        info.beatsPerMeasure = 6;
        strategy.recordSamplesProcessed(samplesToProcess, sampleRate, info);
        remainingSamples = strategy.getRemainingSamples(origSampleRate, origInfo);
        expectWithinAbsoluteError(remainingSamples, 99000.0, .00001);
        info = origInfo;
        
        //change subdivision quantifier
        strategy = AdvanceUsingSamplesStrategy(initialSamples);
        info.subdivisionQuantifier = 8;
        strategy.recordSamplesProcessed(samplesToProcess, sampleRate, info);
        remainingSamples = strategy.getRemainingSamples(origSampleRate, origInfo);
        expectWithinAbsoluteError(remainingSamples, 99000.0, .00001);

    }
    
    void testAdvanceToAndPastEndUsingBeatsStrategy() {
        double sampleRate = 44100;

        PlaybackInfo info;
        info.beatsPerMeasure = 4;
        info.subdivisionQuantifier = 4;
        info.tempo = 120;

        double expectedRemainingSamples = 123480.0;
        //test with 5.6 remaining beats
        AdvanceUsingBeatsStrategy strategy(5.6);
        double remainingSamples = strategy.getRemainingSamples(sampleRate, info);
        expectWithinAbsoluteError(remainingSamples, expectedRemainingSamples, .00001);
        
        strategy.recordSamplesProcessed(expectedRemainingSamples, sampleRate, info);
        remainingSamples = strategy.getRemainingSamples(sampleRate, info);
        expectWithinAbsoluteError(remainingSamples, 0.0, .00001);
        
        strategy = AdvanceUsingBeatsStrategy(5.6);
        strategy.recordSamplesProcessed(expectedRemainingSamples*2, sampleRate, info);
        remainingSamples = strategy.getRemainingSamples(sampleRate, info);
        expectWithinAbsoluteError(remainingSamples, 0.0, .00001);
    }
    
    void testAdvanceToAndPastEndUsingQuarterNotesStrategy() {
        double sampleRate = 44100;

        PlaybackInfo info;
        info.beatsPerMeasure = 4;
        info.subdivisionQuantifier = 4;
        info.tempo = 120;

        double expectedRemainingSamples = 123480.0;
        //test with 5.6 remaining beats
        AdvanceUsingQuarterNoteStrategy strategy(5.6);
        double remainingSamples = strategy.getRemainingSamples(sampleRate, info);
        expectWithinAbsoluteError(remainingSamples, expectedRemainingSamples, .00001);
        
        strategy.recordSamplesProcessed(expectedRemainingSamples, sampleRate, info);
        remainingSamples = strategy.getRemainingSamples(sampleRate, info);
        expectWithinAbsoluteError(remainingSamples, 0.0, .00001);
        
        strategy = AdvanceUsingQuarterNoteStrategy(5.6);
        strategy.recordSamplesProcessed(expectedRemainingSamples*2, sampleRate, info);
        remainingSamples = strategy.getRemainingSamples(sampleRate, info);
        expectWithinAbsoluteError(remainingSamples, 0.0, .00001);
    }
    
    void testAdvanceToAndPastEndUsingSamplesStrategy() {
        double sampleRate = 44100;

        PlaybackInfo info;
        info.beatsPerMeasure = 4;
        info.subdivisionQuantifier = 4;
        info.tempo = 120;

        double expectedRemainingSamples = 123480.0;
        //test with 5.6 remaining beats
        AdvanceUsingSamplesStrategy strategy(expectedRemainingSamples);
        double remainingSamples = strategy.getRemainingSamples(sampleRate, info);
        expectWithinAbsoluteError(remainingSamples, expectedRemainingSamples, .00001);
        
        strategy.recordSamplesProcessed(expectedRemainingSamples, sampleRate, info);
        remainingSamples = strategy.getRemainingSamples(sampleRate, info);
        expectWithinAbsoluteError(remainingSamples, 0.0, .00001);
        
        strategy = AdvanceUsingSamplesStrategy(expectedRemainingSamples);
        strategy.recordSamplesProcessed(expectedRemainingSamples*2, sampleRate, info);
        remainingSamples = strategy.getRemainingSamples(sampleRate, info);
        expectWithinAbsoluteError(remainingSamples, 0.0, .00001);
    }
   
};

// Creating a static instance will automatically add the instance to the array
// returned by UnitTest::getAllTests(), so the test will be included when you call
// UnitTestRunner::runAllTests()

static BeatIteratorAdvanceStrategyTest test;
