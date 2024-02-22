//
//  MidiEventTest.cpp
//  MuseSoundsExplorer
//
//  Created by Jeff Hagelberg on 2/2/24.
//

#include <stdio.h>
#include "../midi/MidiData.h"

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
        testNoTimeSignatureChangesAndTempChangesAtWithinBeat();
        

        testBeatIncrCrossesMeasureBoundary();
        testBeatIncrCrossesMultipleMeasureBoundaries();

        testChangingTempoAndTimeSignature();
        testChangingTempoAndTimeSignatureWithMultipleEventsAtSameTimestamp();
    }
  
    void testNoTempoChangesAndMeasureLengthChangesAtMeasureBoundaries() {
        
        MidiData data;
        double sampleRate = 44100;
        data.setSampleRate(sampleRate);

        std::shared_ptr<MuseSoundsEvent> event1 = createTimeSignatureEvent(0, 4);
        data.addEvent(event1);

        std::shared_ptr<MuseSoundsEvent> event2 = createTimeSignatureEvent(264600, 3); //start of measure 3
        data.addEvent(event2);
        
        std::shared_ptr<MuseSoundsEvent> event3 = createTimeSignatureEvent(463050, 6); //start of measure 5
        data.addEvent(event3);
    
        std::shared_ptr<MuseSoundsEvent> event4 = createTimeSignatureEvent(1058400, 4); //start of measure 8
        data.addEvent(event4);
        
        testNoTempoChangesAndMeasureLengthChangesAtMeasureBoundaries(data, 1);
        testNoTempoChangesAndMeasureLengthChangesAtMeasureBoundaries(data, .5);
        testNoTempoChangesAndMeasureLengthChangesAtMeasureBoundaries(data, .25);
        
        //test advance using samples
        
        PlaybackInfo defaults;
        defaults.beatsPerMeasure = 18;
        defaults.tempo = 80;
        
        std::shared_ptr<BeatIterator> it = data.getBeatIterator(defaults);
        it->advanceUsingSamples(231525);
        expectEquals(2, it->getMeasureNumber());
        expectWithinAbsoluteError(2.75, it->getPreciseMeasureNumber(), .0000001);
        expectWithinAbsoluteError(3.0, it->getElapsedBeatsInMeasure(), .0000001);
        expectEquals(static_cast<unsigned long long>(231525), it->getSampleNumber());
        expectEquals(4, it->getCurrentPlaybackInfo().beatsPerMeasure);
        expectWithinAbsoluteError(80.0f, it->getCurrentPlaybackInfo().tempo, .0000001f);

        
        it = data.getBeatIterator(defaults);
        it->advanceUsingSamples(264600);
        expectEquals(3, it->getMeasureNumber());
        expectWithinAbsoluteError(3.00, it->getPreciseMeasureNumber(), .0000001);
        expectWithinAbsoluteError(0.0, it->getElapsedBeatsInMeasure(), .0000001);
        expectEquals(static_cast<unsigned long long>(264600), it->getSampleNumber());
        expectEquals(3, it->getCurrentPlaybackInfo().beatsPerMeasure);
        expectWithinAbsoluteError(80.0f, it->getCurrentPlaybackInfo().tempo, .0000001f);


        it = data.getBeatIterator(defaults);
        it->advanceUsingSamples(1289925);
        expectEquals(9, it->getMeasureNumber());
        expectWithinAbsoluteError(9.75, it->getPreciseMeasureNumber(), .0000001);
        expectWithinAbsoluteError(3.0, it->getElapsedBeatsInMeasure(), .0000001);
        expectEquals(static_cast<unsigned long long>(1289925), it->getSampleNumber());
        expectEquals(4, it->getCurrentPlaybackInfo().beatsPerMeasure);
        expectWithinAbsoluteError(80.0f, it->getCurrentPlaybackInfo().tempo, .0000001f);
        
    }
    
    void testNoTempoChangesAndMeasureLengthChangesAtMeasureBoundaries(MidiData &data, float beatIncr) {
        
        double sampleRate = 44100;
        PlaybackInfo defaults;
        defaults.beatsPerMeasure = 18;
        defaults.tempo = 80;
        std::shared_ptr<BeatIterator> it = data.getBeatIterator(defaults);
   
        ValidateMeasureOptions options;
        options.setExpectedTempo(defaults.tempo);
        options.setNumBeatsToValidate(8);
        options.setBeatsPerMeasure(4);
        options.setBeatIncrement(beatIncr);
        options.setSamplesPerBeatFromSampleRate(sampleRate);
        
        //validate measures 1 and 2
        validateMeasures(data, defaults, it, options);

        
        //validate measures 3 and 4
        options.setNumBeatsToValidate(6);
        options.setBeatsPerMeasure(3);
        validateMeasures(data, defaults, it, options);

        //validate measures 5, 6, 7
        options.setNumBeatsToValidate(18);
        options.setBeatsPerMeasure(6);
        validateMeasures(data, defaults, it, options);

        //validate measures 8, 9, 10

        options.setNumBeatsToValidate(12);
        options.setBeatsPerMeasure(4);
        validateMeasures(data, defaults, it, options);
    }

    void testNoTempoChangesTimeSignatureChangesOnBeatWithinMeasure() {
        MidiData data;
        double sampleRate = 44100;
        data.setSampleRate(sampleRate);


        std::shared_ptr<MuseSoundsEvent> event1 = createTimeSignatureEvent(0, 4);
        data.addEvent(event1);

        std::shared_ptr<MuseSoundsEvent> event2 = createTimeSignatureEvent(264600, 3); //start of measure 3
        data.addEvent(event2);
        
        std::shared_ptr<MuseSoundsEvent> event3 = createTimeSignatureEvent(429975, 6); //start of beat 4 of measure 3
        data.addEvent(event3);
    
   
        PlaybackInfo defaults;
        defaults.beatsPerMeasure = 18;
        defaults.tempo = 80;
        std::shared_ptr<BeatIterator> it = data.getBeatIterator(defaults);
             int expectedSamplesPerBeat = static_cast<int>(sampleRate * 60.0 / defaults.tempo);

        ValidateMeasureOptions options;
        options.setNumBeatsToValidate(8);
        options.setBeatsPerMeasure(4);
        options.setExpectedTempo(defaults.tempo);
        options.setExpectedSamplesPerBeat(expectedSamplesPerBeat);
        options.setBeatIncrement(1.0f);
        
        
        //validate measures 1 and 2
        validateMeasures(data, defaults, it, options);

        //validate measure 3 -- should be a full 3 beat measure
        //validate measure 4 -- should only have 2 beats since it was truncated
        options.setNumBeatsToValidate(5);
        options.setBeatsPerMeasure(3);
        
        validateMeasures(data, defaults, it, options);

        
        //validate measures 5, 6

        //explicitly reset measure number since last measure was truncated
        options.setStartMeasure(5);
        options.setInitialBeatInStartMeasure(0);
        options.setBeatsPerMeasure(6);
        options.setNumBeatsToValidate(12);
        validateMeasures(data, defaults, it, options);


    }
    
    void testNoTempoChangesTimeSignatureChangesWithinBeat() {
        MidiData data;
        double sampleRate = 44100;
        data.setSampleRate(sampleRate);


        std::shared_ptr<MuseSoundsEvent> event1 = createTimeSignatureEvent(0, 4);
        data.addEvent(event1);

        std::shared_ptr<MuseSoundsEvent> event2 = createTimeSignatureEvent(200000, 3); //in the middle of beat 2 of measure 2
        data.addEvent(event2);
        
        std::shared_ptr<MuseSoundsEvent> event3 = createTimeSignatureEvent(210000, 5); //before beat finishes
        data.addEvent(event3);

        std::shared_ptr<MuseSoundsEvent> event4 = createTimeSignatureEvent(220000, 4); //before beat finishes
        data.addEvent(event4);

        std::shared_ptr<MuseSoundsEvent> event5 = createTimeSignatureEvent(352300, 6); //start of measure 6
        data.addEvent(event5);

   
        PlaybackInfo defaults;
        defaults.beatsPerMeasure = 18;
        defaults.tempo = 80;
        std::shared_ptr<BeatIterator> it = data.getBeatIterator(defaults);

        double expectedSamplesPerBeat = sampleRate * 60.0 / defaults.tempo;
  
        
        ValidateMeasureOptions options;
        options.setExpectedSamplesPerBeat(expectedSamplesPerBeat);
        options.setExpectedTempo(defaults.tempo);
        options.setBeatsPerMeasure(4);
        options.setBeatIncrement(1.0f);
        options.setNumBeatsToValidate(4);
        //validate measures 1 -- should have 4 full beats
        validateMeasures(data, defaults, it, options);
        
        options.setNumBeatsToValidate(2);
        
       // options.setEffectiveBeatsPerMeasure(3);
    
        //validate measure 2 -- should be truncated to 3 beats.  Last beat should be shortened to 1550 samples

        validateMeasures(data, defaults, it, options);
        
        options.setNumBeatsToValidate(1);
        options.setExpectedSamplesPerBeat(1550);
        validateMeasures(data, defaults, it, options);
        
        options.setBeatsPerMeasure(3);
        options.setNumBeatsToValidate(1);
        options.setExpectedSamplesPerBeat(10000);
        
        //reset measure position since last measure was truncated
        options.setStartMeasure(3);
        options.setInitialBeatInStartMeasure(0);
        
        //validate measure 3 - should be 10000 samples, 1 beat
        validateMeasures(data, defaults, it, options);

        
        //rest measure position since last measure was truncated
        options.setStartMeasure(4);
        options.setInitialBeatInStartMeasure(0);
        options.setBeatsPerMeasure(5);
        options.setNumBeatsToValidate(1);
        options.setExpectedSamplesPerBeat(10000);
        
        //validate measure 4 - should be 10000 samples, 1 beat
        validateMeasures(data, defaults, it, options);
  
        options.setBeatsPerMeasure(4);
        options.setNumBeatsToValidate(4);
        options.setExpectedSamplesPerBeat(expectedSamplesPerBeat);
        //rest measure position since last measure was truncated
        options.setStartMeasure(5);
        options.setInitialBeatInStartMeasure(0);
        
        //validate measure 5 - should be 4 full beats
        validateMeasures(data, defaults, it, options);
        
        options.setNumBeatsToValidate(12);
        options.setBeatsPerMeasure(6);
        //validate measures 6,7 should be 6 full beats
        validateMeasures(data, defaults, it, options);
    }
    
    
    void testIgnoreZeroLengthMeasuresWithConstantTempo() {
        
        MidiData data;
        double sampleRate = 44100;
        data.setSampleRate(sampleRate);
        
        //zero length measure should be skipped
        std::shared_ptr<MuseSoundsEvent> event1a = createTimeSignatureEvent(0, 16);
        data.addEvent(event1a);
        
        
        std::shared_ptr<MuseSoundsEvent> event1b = createTimeSignatureEvent(0, 12);
        data.addEvent(event1b);
        
        std::shared_ptr<MuseSoundsEvent> event1c = createTimeSignatureEvent(0, 4);
        data.addEvent(event1c);

        
        std::shared_ptr<MuseSoundsEvent> event2a = createTimeSignatureEvent(200000, 17);
        data.addEvent(event2a);
        
        std::shared_ptr<MuseSoundsEvent> event2b = createTimeSignatureEvent(200000, 3); //in the middle of beat 2 of measure 2
        data.addEvent(event2b);
        
        std::shared_ptr<MuseSoundsEvent> event3a = createTimeSignatureEvent(210000, 33); //before beat finishes
        data.addEvent(event3a);

        std::shared_ptr<MuseSoundsEvent> event3b = createTimeSignatureEvent(210000, 5); //before beat finishes
        data.addEvent(event3b);
        
        std::shared_ptr<MuseSoundsEvent> event4a = createTimeSignatureEvent(220000, 8); //before beat finishes
        data.addEvent(event4a);

        std::shared_ptr<MuseSoundsEvent> event4b = createTimeSignatureEvent(220000, 16); //before beat finishes
        data.addEvent(event4b);
        
        std::shared_ptr<MuseSoundsEvent> event4c = createTimeSignatureEvent(220000, 4); //before beat finishes
        data.addEvent(event4c);
        
        std::shared_ptr<MuseSoundsEvent> event5a = createTimeSignatureEvent(352300, 16); //start of measure 6
        data.addEvent(event5a);
        
        std::shared_ptr<MuseSoundsEvent> event5b = createTimeSignatureEvent(352300, 6); //start of measure 6
        data.addEvent(event5b);
        
        PlaybackInfo defaults;
        defaults.beatsPerMeasure = 18;
        defaults.tempo = 80;
        std::shared_ptr<BeatIterator> it = data.getBeatIterator(defaults);

        double expectedSamplesPerBeat = sampleRate * 60.0 / defaults.tempo;
        
        //validate measures 1 and the 2 first beats of measure 2
        
        ValidateMeasureOptions options;
        options.setNumBeatsToValidate(6);
        options.setExpectedSamplesPerBeat(expectedSamplesPerBeat);
        options.setExpectedTempo(defaults.tempo);
        options.setBeatsPerMeasure(4);
        options.setBeatIncrement(1.0f);
        validateMeasures(data, defaults, it, options);
        
        options.setNumBeatsToValidate(1);
        options.setExpectedSamplesPerBeat(1550);
        
        validateMeasures(data, defaults, it, options);
        
        options.setNumBeatsToValidate(1);
        options.setBeatsPerMeasure(3);
        options.setExpectedSamplesPerBeat(10000);
        
        //validate measure 3 - should be 10000 samples, 1 beat
        validateMeasures(data, defaults, it, options);

        options.setNumBeatsToValidate(1);
        options.setBeatsPerMeasure(5);
        options.setExpectedSamplesPerBeat(10000);
        //previous measure was truncated
        options.setStartMeasure(4);
        options.setInitialBeatInStartMeasure(0);


        //validate measure 4 - should be 10000 samples, 1 beat
        validateMeasures(data, defaults, it, options);

        
        options.setNumBeatsToValidate(4);
        options.setBeatsPerMeasure(4);
        //previous measure was truncated
        options.setStartMeasure(5);
        options.setInitialBeatInStartMeasure(0);
        options.setExpectedSamplesPerBeat(expectedSamplesPerBeat);
        
        //validate measure 5 - should be 4 full beats
        validateMeasures(data, defaults, it, options);
        
        //validate measures 6,7 should be 6 full beats
        options.setNumBeatsToValidate(12);
        options.setBeatsPerMeasure(6);
        validateMeasures(data, defaults, it, options);
 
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


        std::shared_ptr<MuseSoundsEvent> event1 = createTempoEvent(0, 80);
        data.addEvent(event1);

        std::shared_ptr<MuseSoundsEvent> event2 = createTempoEvent(264600, 120); //start of measure 3
        data.addEvent(event2);
        
        std::shared_ptr<MuseSoundsEvent> event3 = createTempoEvent(441000, 60); //start of measure 5
        data.addEvent(event3);
    
        std::shared_ptr<MuseSoundsEvent> event4 = createTempoEvent(1146600, 80); //start of measure 9
        data.addEvent(event4);
        
        PlaybackInfo defaults;
        defaults.beatsPerMeasure = 4;
        defaults.tempo = 135;
        std::shared_ptr<BeatIterator> it = data.getBeatIterator(defaults);

        ValidateMeasureOptions options;
        options.setBeatIncrement(beatIncr);
        options.setBeatsPerMeasure(defaults.beatsPerMeasure);
        options.setNumBeatsToValidate(8);
        options.setExpectedTempo(80.0);
        options.setSamplesPerBeatFromSampleRate(sampleRate);

        //validate measures 1 and 2
        validateMeasures(data, defaults, it, options);
        
        //validate measures 3 and 4
        options.setExpectedTempo(120);
        options.setSamplesPerBeatFromSampleRate(sampleRate);
        options.setNumBeatsToValidate(8);
        validateMeasures(data, defaults, it, options);
        
        //validate measures 5, 6, 7, 8
        options.setExpectedTempo(60);
        options.setNumBeatsToValidate(16);
        options.setSamplesPerBeatFromSampleRate(sampleRate);
        validateMeasures(data, defaults, it, options);
       
        //validate measures 9, 10
        options.setNumBeatsToValidate(8);
        options.setExpectedTempo(80);
        options.setSamplesPerBeatFromSampleRate(sampleRate);
        validateMeasures(data, defaults, it, options);

    }
    
    
    void testNoTimeSignatureChangesAndTempChangesOnBeatWithinMeasure() {
        float beatIncr = 1.0;
        MidiData data;
        double sampleRate = 44100;
        data.setSampleRate(sampleRate);


        std::shared_ptr<MuseSoundsEvent> event1 = createTempoEvent(0, 80);
        data.addEvent(event1);

        std::shared_ptr<MuseSoundsEvent> event2 = createTempoEvent(198450, 120); //start of measure 2 beat 1
        data.addEvent(event2);
        
        std::shared_ptr<MuseSoundsEvent> event3 = createTempoEvent(352800, 60); //start of measure 4 beat 2
        data.addEvent(event3);
    
        std::shared_ptr<MuseSoundsEvent> event4 = createTempoEvent(1146600, 80); //start of measure 8 beat 4
        data.addEvent(event4);
        
        PlaybackInfo defaults;
        defaults.beatsPerMeasure = 4;
        defaults.tempo = 135;
        std::shared_ptr<BeatIterator> it = data.getBeatIterator(defaults);

        ValidateMeasureOptions options;
        options.setNumBeatsToValidate(6);
        options.setBeatsPerMeasure(defaults.beatsPerMeasure);
        options.setBeatIncrement(beatIncr);
        options.setExpectedTempo(80);
        options.setSamplesPerBeatFromSampleRate(sampleRate);

        //validate measures 1 and 2
        validateMeasures(data, defaults, it, options);
        
        options.setNumBeatsToValidate(7);
        options.setExpectedTempo(120);
        options.setSamplesPerBeatFromSampleRate(sampleRate);


        validateMeasures(data, defaults, it, options);
        
        options.setExpectedTempo(60);
        options.setNumBeatsToValidate(18);
        options.setSamplesPerBeatFromSampleRate(sampleRate);
        
        validateMeasures(data, defaults, it, options);
        
        options.setExpectedTempo(80);
        options.setNumBeatsToValidate(9);
        options.setSamplesPerBeatFromSampleRate(sampleRate);

    }
    
    void testNoTimeSignatureChangesAndTempChangesAtWithinBeat() {
        float beatIncr = 1.0;
        MidiData data;
        double sampleRate = 44100;
        data.setSampleRate(sampleRate);

        
        std::shared_ptr<MuseSoundsEvent> event1 = createTempoEvent(0, 60);
        data.addEvent(event1);

        std::shared_ptr<MuseSoundsEvent> event2 = createTempoEvent(143325, 90); //measure 1, beat 3.25
        data.addEvent(event2);
        
        std::shared_ptr<MuseSoundsEvent> event3 = createTempoEvent(150675, 100); //measure 1, beat 3.5
        data.addEvent(event3);
        
        std::shared_ptr<MuseSoundsEvent> event4 = createTempoEvent(157290, 150); //measure 1, beat 3.75
        data.addEvent(event4);
        
        std::shared_ptr<MuseSoundsEvent> event5 = createTempoEvent(196980, 120); //measure 2, beat 2
        data.addEvent(event5);

        std::shared_ptr<MuseSoundsEvent> event6 = createTempoEvent(351330, 60); //measure 4, beat 1
        data.addEvent(event6);

        std::shared_ptr<MuseSoundsEvent> event7 = createTempoEvent(549780, 70); //measure 4, beat 1
        data.addEvent(event7);

        std::shared_ptr<MuseSoundsEvent> event8 = createTempoEvent(1060080, 100); //measure 8, beat 3
        data.addEvent(event8);

        std::shared_ptr<MuseSoundsEvent> event9 = createTempoEvent(1152690, 90); //measure 9, beat 2.5
        data.addEvent(event9);
        
        
        PlaybackInfo defaults;
        defaults.beatsPerMeasure = 4;
        defaults.tempo = 135;
        std::shared_ptr<BeatIterator> it = data.getBeatIterator(defaults);


        ValidateMeasureOptions options;
        options.setNumBeatsToValidate(4);
        options.setBeatsPerMeasure(defaults.beatsPerMeasure);
        options.setBeatIncrement(beatIncr);
        options.setExpectedTempo(60.0);
        options.setSamplesPerBeatFromSampleRate(sampleRate);

        //validate measure 1
        validateMeasures(data, defaults, it, options);
        
        
        //validate measure 2 beats 0 and 1
        options.setExpectedTempo(150);
        //expected start sample needs to be updated due to the tempo changes
        options.setStartSample(161700);
        options.setSamplesPerBeatFromSampleRate(sampleRate);
        options.setNumBeatsToValidate(2);
        validateMeasures(data, defaults, it, options);
        
        //validate measure 2 beat 2 to measure 4 beat 0
        options.setNumBeatsToValidate(7);
        options.setExpectedTempo(120);
        options.setSamplesPerBeatFromSampleRate(sampleRate);
        validateMeasures(data, defaults, it, options);
        
        //validate measure 4 beat 1 to measure 5 beat 1
        options.setNumBeatsToValidate(5);
        options.setExpectedTempo(60);
        options.setSamplesPerBeatFromSampleRate(sampleRate);
        validateMeasures(data, defaults, it, options);
        
        //validate measure 5 beat 2 to measure 8 beat 2
        options.setNumBeatsToValidate(13);
        options.setExpectedTempo(70);
        options.setSamplesPerBeatFromSampleRate(sampleRate);
        //need to adjust expected start sample due to tempo change at sample 549780
        options.setStartSample(568680);
        validateMeasures(data, defaults, it, options);
        
        //validate measure 8 beat 3 to measure 9 beat 2
        options.setNumBeatsToValidate(4);
        options.setExpectedTempo(100);
        options.setSamplesPerBeatFromSampleRate(sampleRate);
        validateMeasures(data, defaults, it, options);

        //validate measure 9 beat 3 to measure 10 beat 3
        //need to update expected start sample due to tempo change at sample 1152690
        options.setStartSample(1167390);
        options.setExpectedTempo(90);
        options.setSamplesPerBeatFromSampleRate(sampleRate);
        validateMeasures(data, defaults, it, options);
    }
    
    void testBeatIncrCrossesMeasureBoundary() {
        MidiData data;
        double sampleRate = 44100;
        data.setSampleRate(sampleRate);
        
        
        PlaybackInfo defaults;
        defaults.beatsPerMeasure = 4;
        defaults.tempo = 120;
        std::shared_ptr<BeatIterator> it = data.getBeatIterator(defaults);
        
        it->advanceUsingBeats(3);
        expectEquals(1, it->getMeasureNumber());
        expectWithinAbsoluteError(it->getPreciseMeasureNumber(), 1.75, .0001);
        
        it->advanceUsingBeats(2);
        expectEquals(2, it->getMeasureNumber());
        expectWithinAbsoluteError(it->getPreciseMeasureNumber(), 2.25, .0001);
    }
    
    void testBeatIncrCrossesMultipleMeasureBoundaries() {
        MidiData data;
        double sampleRate = 44100;
        data.setSampleRate(sampleRate);
        
        
        PlaybackInfo defaults;
        defaults.beatsPerMeasure = 4;
        defaults.tempo = 120;
        std::shared_ptr<BeatIterator> it = data.getBeatIterator(defaults);
        
        it->advanceUsingBeats(3);
        expectEquals(1, it->getMeasureNumber());
        expectWithinAbsoluteError(it->getPreciseMeasureNumber(), 1.75, .0001);
        it->advanceUsingBeats(8);
        expectEquals(3, it->getMeasureNumber());
        expectWithinAbsoluteError(it->getPreciseMeasureNumber(), 3.75, .0001);
 
    }

    void testChangingTempoAndTimeSignature() {
        testChangingTempoAndTimeSignature(1.0);
        testChangingTempoAndTimeSignature(0.5);
        testChangingTempoAndTimeSignature(0.25);
    }
    

    
    void testChangingTempoAndTimeSignature(float beatIncr) {
        
        MidiData data;
        double sampleRate = 44100;
        data.setSampleRate(sampleRate);
        
        std::shared_ptr<MuseSoundsEvent> event0a = createTempoEvent(0, 80);
        data.addEvent(event0a);

        std::shared_ptr<MuseSoundsEvent> event0b = createTimeSignatureEvent(0, 4);
        data.addEvent(event0b);
        
        std::shared_ptr<MuseSoundsEvent> event2 = createTimeSignatureEvent(132300, 3); //measure 2 beat 0
        data.addEvent(event2);
        
        std::shared_ptr<MuseSoundsEvent> event3 = createTempoEvent(264600, 120); //measure 3 beat 1
        data.addEvent(event3);
        
        std::shared_ptr<MuseSoundsEvent> event4 = createTimeSignatureEvent(308700, 4); //measure 4 beat 0
        data.addEvent(event4);
        
        std::shared_ptr<MuseSoundsEvent> event5 = createTempoEvent(441000, 60); //measure 6, beat 0
        data.addEvent(event5);

        std::shared_ptr<MuseSoundsEvent> event6 = createTimeSignatureEvent(441000, 6); //measure 6, beat 0
        data.addEvent(event6);

        std::shared_ptr<MuseSoundsEvent> event7 = createTempoEvent(705600, 120); //measure 7, beat 0
        data.addEvent(event7);

        std::shared_ptr<MuseSoundsEvent> event8 = createTempoEvent(926100, 80); //measure 10, beat 0
        TimeSignatureInfo tsInfo;
        tsInfo.beatsPerMeasure = 4;
        event8->newTimeSignature = tsInfo;
        data.addEvent(event8);

        validateChangingTempoAndTimeSignatureUseCase(beatIncr, data, sampleRate);
    }
    
    void validateChangingTempoAndTimeSignatureUseCase(float beatIncr, MidiData &data, double sampleRate) {
        
        PlaybackInfo defaults;
        defaults.beatsPerMeasure = 12;
        defaults.tempo = 135;
        std::shared_ptr<BeatIterator> it = data.getBeatIterator(defaults);
        
        
        ValidateMeasureOptions options;
        options.setNumBeatsToValidate(4);
        options.setBeatsPerMeasure(4);
        options.setBeatIncrement(beatIncr);
        options.setExpectedTempo(80);
        options.setSamplesPerBeatFromSampleRate(sampleRate);
        
        //validate measure 1
        validateMeasures(data, defaults, it, options);
        
        //validate measure 2 beat 0 to measure 3 beat 0
        options.setNumBeatsToValidate(4);
        options.setBeatsPerMeasure(3);
        validateMeasures(data, defaults, it, options);
        
        //validate measure 3 beat 1 to measure 3 beat 2
        options.setNumBeatsToValidate(2);
        options.setExpectedTempo(120);
        options.setSamplesPerBeatFromSampleRate(sampleRate);
        validateMeasures(data, defaults, it, options);
        
        //validate measure 4 beat 0 to measure 5 beat 1
        
        options.setNumBeatsToValidate(6);
        options.setBeatsPerMeasure(4);
        validateMeasures(data, defaults, it, options);
        
        //validate measure 6 (measure 6 beat 0 to measure 6 beat 5)
        options.setBeatsPerMeasure(6);
        options.setExpectedTempo(60);
        options.setNumBeatsToValidate(6);
        options.setSamplesPerBeatFromSampleRate(sampleRate);
        //prev measure was truncated.  Reset expected measure position
        options.setStartMeasure(6);
        options.setInitialBeatInStartMeasure(0);
        validateMeasures(data, defaults, it, options);
        
        //validate measure 7 beat 0 to measure 9 beat 3 (all of measure 7 to 8.  Measure 9 is truncated)
        options.setNumBeatsToValidate(10);
        options.setExpectedTempo(120);
        options.setSamplesPerBeatFromSampleRate(sampleRate);
        validateMeasures(data, defaults, it, options);
        
        //validate measure 10 beat 0 to measure 11 beat 3 (all of measures 10 an 11)
        //measure 9 was truncated.  Reset expected measure position
        options.setStartMeasure(9);
        options.setInitialBeatInStartMeasure(0);
        options.setExpectedTempo(80);
        options.setBeatsPerMeasure(4);
        options.setSamplesPerBeatFromSampleRate(sampleRate);
        validateMeasures(data, defaults, it, options);
        
        //test advance using samples
        
        it = data.getBeatIterator(defaults);
        it->advanceUsingSamples(33075);
        expectEquals(1, it->getMeasureNumber());
        expectWithinAbsoluteError(1.25, it->getPreciseMeasureNumber(), .0000001);
        expectWithinAbsoluteError(1.0, it->getElapsedBeatsInMeasure(), .0000001);
        expectEquals(static_cast<unsigned long long>(33075), it->getSampleNumber());
        expectEquals(4, it->getCurrentPlaybackInfo().beatsPerMeasure);
        expectWithinAbsoluteError(80.0f, it->getCurrentPlaybackInfo().tempo, .0000001f);
        
        it = data.getBeatIterator(defaults);
        it->advanceUsingSamples(396900);
        expectEquals(5, it->getMeasureNumber());
        expectWithinAbsoluteError(5.0, it->getPreciseMeasureNumber(), .0000001);
        expectWithinAbsoluteError(0.0, it->getElapsedBeatsInMeasure(), .0000001);
        expectEquals(static_cast<unsigned long long>(396900), it->getSampleNumber());
        expectEquals(4, it->getCurrentPlaybackInfo().beatsPerMeasure);
        expectWithinAbsoluteError(120.0f, it->getCurrentPlaybackInfo().tempo, .0000001f);
        
        //advance to a random time in samples
        it = data.getBeatIterator(defaults);
        it->advanceUsingSamples(400000);
        expectEquals(5, it->getMeasureNumber());
        expectWithinAbsoluteError(5.0351473922902494, it->getPreciseMeasureNumber(), .0000001);
        expectWithinAbsoluteError(0.14058956916099774, it->getElapsedBeatsInMeasure(), .0000001);
        expectEquals(static_cast<unsigned long long>(400000), it->getSampleNumber());
        expectEquals(4, it->getCurrentPlaybackInfo().beatsPerMeasure);
        expectWithinAbsoluteError(120.0f, it->getCurrentPlaybackInfo().tempo, .0000001f);
        
        
    }
    

    void testChangingTempoAndTimeSignatureWithMultipleEventsAtSameTimestamp() {
   
        MidiData data;
        double sampleRate = 44100;
        data.setSampleRate(sampleRate);


        std::shared_ptr<MuseSoundsEvent> event8 = createTempoEvent(0, 120);
        data.addEvent(event8);

        std::shared_ptr<MuseSoundsEvent> event17 = createTimeSignatureEvent(0, 12);
        data.addEvent(event17);
        
        std::shared_ptr<MuseSoundsEvent> event9 = createTempoEvent(0, 60);
        data.addEvent(event9);
        
        std::shared_ptr<MuseSoundsEvent> event18 = createTimeSignatureEvent(0, 6);
        data.addEvent(event18);
        
        std::shared_ptr<MuseSoundsEvent> event10 = createTempoEvent(0, 80);
        data.addEvent(event10);
        
       
        std::shared_ptr<MuseSoundsEvent> event19 = createTimeSignatureEvent(0, 8);
        data.addEvent(event19);
       
        std::shared_ptr<MuseSoundsEvent> event20 = createTimeSignatureEvent(0, 4);
        data.addEvent(event20);
        
        
        std::shared_ptr<MuseSoundsEvent> event28 = createTimeSignatureEvent(132300, 12); //measure 2 beat 0
        data.addEvent(event28);
        
        
        std::shared_ptr<MuseSoundsEvent> event29 = createTimeSignatureEvent(132300, 8); //measure 2 beat 0
        data.addEvent(event29);
        
        std::shared_ptr<MuseSoundsEvent> event30 = createTimeSignatureEvent(132300, 3); //measure 2 beat 0
        data.addEvent(event30);
        
        
        std::shared_ptr<MuseSoundsEvent> event38 = createTempoEvent(264600, 60); //measure 3 beat 1
        data.addEvent(event38);
        
        std::shared_ptr<MuseSoundsEvent> event39 = createTempoEvent(264600, 72); //measure 3 beat 1
        data.addEvent(event39);
        
        std::shared_ptr<MuseSoundsEvent> event40 = createTempoEvent(264600, 120); //measure 3 beat 1
        data.addEvent(event40);
        
        

        std::shared_ptr<MuseSoundsEvent> event48 = createTimeSignatureEvent(308700, 12); //measure 4 beat 0
        data.addEvent(event48);
        
        std::shared_ptr<MuseSoundsEvent> event49 = createTimeSignatureEvent(308700, 6); //measure 4 beat 0
        data.addEvent(event49);
        
        std::shared_ptr<MuseSoundsEvent> event50 = createTimeSignatureEvent(308700, 4); //measure 4 beat 0
        data.addEvent(event50);
        
        
        std::shared_ptr<MuseSoundsEvent> event58 = createTempoEvent(441000, 64); //measure 6, beat 0
        data.addEvent(event58);
        
        std::shared_ptr<MuseSoundsEvent> event59 = createTempoEvent(441000, 70); //measure 6, beat 0
        data.addEvent(event59);
        
        std::shared_ptr<MuseSoundsEvent> event60 = createTempoEvent(441000, 60); //measure 6, beat 0
        data.addEvent(event60);

        

        std::shared_ptr<MuseSoundsEvent> event68 = createTimeSignatureEvent(441000, 13); //measure 6, beat 0
        data.addEvent(event68);
        
        std::shared_ptr<MuseSoundsEvent> event69 = createTimeSignatureEvent(441000, 7); //measure 6, beat 0
        data.addEvent(event69);
        
        std::shared_ptr<MuseSoundsEvent> event70 = createTimeSignatureEvent(441000, 6); //measure 6, beat 0
        data.addEvent(event70);

        
        
        std::shared_ptr<MuseSoundsEvent> event78 = createTempoEvent(705600, 53); //measure 7, beat 0
        data.addEvent(event78);
        
        std::shared_ptr<MuseSoundsEvent> event79 = createTempoEvent(705600, 135); //measure 7, beat 0
        data.addEvent(event79);
        
        std::shared_ptr<MuseSoundsEvent> event80 = createTempoEvent(705600, 120); //measure 7, beat 0
        data.addEvent(event80);

        
        std::shared_ptr<MuseSoundsEvent> event88 = createTempoEvent(926100, 13); //measure 10, beat 0
        TimeSignatureInfo tsInfo1;
        tsInfo1.beatsPerMeasure = 8;
        event88->newTimeSignature = tsInfo1;
        data.addEvent(event88);
        
        std::shared_ptr<MuseSoundsEvent> event89 = createTempoEvent(926100, 56); //measure 10, beat 0
        TimeSignatureInfo tsInfo2;
        tsInfo2.beatsPerMeasure = 15;
        event89->newTimeSignature = tsInfo2;
        data.addEvent(event89);
        
        std::shared_ptr<MuseSoundsEvent> event90 = createTempoEvent(926100, 80); //measure 10, beat 0
        TimeSignatureInfo tsInfo3;
        tsInfo3.beatsPerMeasure = 4;
        event90->newTimeSignature = tsInfo3;
        data.addEvent(event90);

        validateChangingTempoAndTimeSignatureUseCase(1.0, data, sampleRate);
    }

    
    
    double calculateSamplesPerBeat(float beatIncr, int sampleRate, float tempo) {
        return beatIncr * sampleRate * 60.0 / tempo;
    }


    class ValidateMeasureOptions {
    private:
        int beatsPerMeasure;
        int startMeasure = 1;
        double beatInStartMeasure = 0;
        double startSample = 0;
        double expectedSamplesPerBeat;
        float expectedTempo;
        float beatIncr;
        int numBeatsToValidate;
        double totalBeatsValidated = 0;
    public:

        void setNumBeatsToValidate(int n) {
            this->numBeatsToValidate = n;
        }
        
        void incrementBeatsValidated(double value) {
            totalBeatsValidated += value;
        }
        
        double getTotalBeatsValidated() {
            return totalBeatsValidated;
        }
        
        void setSamplesPerBeatFromSampleRate(double sampleRate) {
            expectedSamplesPerBeat = beatIncr * sampleRate * 60.0 / expectedTempo;
        }
        
        void setBeatIncrement(float newBeatIncr) {
            this->beatIncr = newBeatIncr;
        }
        
        int getNumBeatsToValidate() {
          
            return numBeatsToValidate;
        }
        
        void setBeatsPerMeasure(int newBeatsPerMeasure) {
            this->beatsPerMeasure = newBeatsPerMeasure;
        }
        
        
       void setInitialBeatInStartMeasure(double beat) {
            this->beatInStartMeasure = beat;
        }
        
       void setExpectedSamplesPerBeat(double samplesPerBeat) {
            this->expectedSamplesPerBeat = samplesPerBeat;
        }
        
        void setStartSample(double newStartSample) {
            this->startSample = newStartSample;
        }
        
       void setStartMeasure(int newStartMeasure) {
            this->startMeasure = newStartMeasure;
        }
        
        
       void setExpectedTempo(float newExpectedTempo) {
            this->expectedTempo = newExpectedTempo;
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
        
        int getBeatsPerMeasure() {
            return beatsPerMeasure;
        }
        
        
        double getExpectedSamplesPerBeat() {
            return expectedSamplesPerBeat;
        }
        
        int getStartMeasure() {
            return startMeasure;
        }
        
        float getExpectedTempo() {
            return expectedTempo;
        }
        
    };
    
    /**
     * Returns final sample number
     * nominalBeatsPerMeasure - reported beats per measure in iterator
     * effectiveBeatsPerMeasure - actual beats per measure - will be shorter if measure is truncated due to a time signature change
     */
    void validateMeasures(MidiData &data, PlaybackInfo& defaults, std::shared_ptr<BeatIterator> it, ValidateMeasureOptions & options) {
        double currentSample = options.getStartSample();
        int currentMeasure = options.getStartMeasure();
        double currentBeat = options.getInitialBeatInStartMeasure();
        double beatsProcessed = 0;

        bool done = false;
        double beatsToProcess = options.getNumBeatsToValidate();
        while(!done) {
            
            if (currentBeat >= options.getBeatsPerMeasure()) {
                currentBeat=0;
                currentMeasure++;
            }
            
            if(beatsProcessed >= beatsToProcess) {
                done = true;
                options.setStartMeasure(currentMeasure);
                options.setInitialBeatInStartMeasure(currentBeat);
                break;
            }
            
            expectEquals(static_cast<unsigned long long>(currentSample), it->getSampleNumber());
            expectEquals(currentMeasure, it->getMeasureNumber());
            expectWithinAbsoluteError(currentMeasure + currentBeat/options.getBeatsPerMeasure(), it->getPreciseMeasureNumber(), .00001);
            expectWithinAbsoluteError(currentBeat, it->getElapsedBeatsInMeasure(), .00001);

            expectWithinAbsoluteError(options.getExpectedTempo(), it->getCurrentPlaybackInfo().tempo, .00001f);
            expectEquals(options.getBeatsPerMeasure(), it->getCurrentPlaybackInfo().beatsPerMeasure);

            //validate navigate to exact sample number
            std::shared_ptr<BeatIterator> it2 = data.getBeatIterator(defaults);
            it2->advanceUsingSamples(currentSample);
            expectEquals(static_cast<unsigned long long>(currentSample), it2->getSampleNumber());
            expectEquals(currentMeasure, it2->getMeasureNumber());
            expectWithinAbsoluteError(currentMeasure + currentBeat/options.getBeatsPerMeasure(), it2->getPreciseMeasureNumber(), .00001);
            expectWithinAbsoluteError(currentBeat, it2->getElapsedBeatsInMeasure(), .00001);

            expectWithinAbsoluteError(options.getExpectedTempo(), it2->getCurrentPlaybackInfo().tempo, .00001f);
            expectEquals(options.getBeatsPerMeasure(), it2->getCurrentPlaybackInfo().beatsPerMeasure);
            
            //validate navigate to exact beat number
            
            std::shared_ptr<BeatIterator> it3 = data.getBeatIterator(defaults);
            it3->advanceUsingBeats(options.getTotalBeatsValidated());
            expectEquals(static_cast<unsigned long long>(currentSample), it3->getSampleNumber());
            expectEquals(currentMeasure, it3->getMeasureNumber());
            expectWithinAbsoluteError(currentMeasure + currentBeat/options.getBeatsPerMeasure(), it3->getPreciseMeasureNumber(), .00001);
            expectWithinAbsoluteError(currentBeat, it3->getElapsedBeatsInMeasure(), .00001);

            expectWithinAbsoluteError(options.getExpectedTempo(), it3->getCurrentPlaybackInfo().tempo, .00001f);
            expectEquals(options.getBeatsPerMeasure(), it3->getCurrentPlaybackInfo().beatsPerMeasure);
            
            currentSample += options.getExpectedSamplesPerBeat();
            currentBeat += options.getBeatIncrement();
            beatsProcessed += options.getBeatIncrement();
            options.incrementBeatsValidated(options.getBeatIncrement());
            it->advanceUsingBeats(options.getBeatIncrement());
        }
        options.setStartSample(currentSample);
    }
};


// Creating a static instance will automatically add the instance to the array
// returned by UnitTest::getAllTests(), so the test will be included when you call
// UnitTestRunner::runAllTests()

static BeatIteratorTest test;
