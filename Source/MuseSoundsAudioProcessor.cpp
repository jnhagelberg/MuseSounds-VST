//
//  MuseSoundsAudioProcessor.cpp
//  MUSE_SOUNDS_EXPLORER
//
//  Created by Jeff Hagelberg on 1/5/24.
//

#include <stdio.h>

#include "MuseSoundsAudioProcessor.h"

MuseSoundsAudioProcesor::MuseSoundsAudioProcesor() {

    //TODO: make sample lib pointer a Singleton
    //  this->addParameter(<#AudioProcessorParameter *#>)
}

void MuseSoundsAudioProcesor::prepareToPlay (double sampleRate, int) {
    
}

void MuseSoundsAudioProcesor::releaseResources() {
    
}
bool MuseSoundsAudioProcesor::isBusesLayoutSupported (const BusesLayout& layouts) const {
    //TODO
    return true;
}
AudioProcessorEditor* MuseSoundsAudioProcesor::createEditor() {
    //TBD
    return nullptr;
}
bool MuseSoundsAudioProcesor::hasEditor() const {
    return true;
}
const juce::String MuseSoundsAudioProcesor::getName() const {
    return "Muse Sounds";
}
bool MuseSoundsAudioProcesor::acceptsMidi() const {
    return true;
}
bool MuseSoundsAudioProcesor::producesMidi() const {
    return false;
}
bool MuseSoundsAudioProcesor::isMidiEffect() const {
    return false;
}
double MuseSoundsAudioProcesor::getTailLengthSeconds() const {
    return 0.0;
}
//program  information
int MuseSoundsAudioProcesor::getNumPrograms() {
    return 0;
}
int MuseSoundsAudioProcesor::getCurrentProgram() {
    return 0;
}
void MuseSoundsAudioProcesor::setCurrentProgram (int) {
    return;
}
const juce::String MuseSoundsAudioProcesor::getProgramName (int) {
    return "None";
}
void MuseSoundsAudioProcesor::changeProgramName (int, const String&) {
    return;
}
//state information
void MuseSoundsAudioProcesor::getStateInformation (MemoryBlock&) {
    return;
}
void MuseSoundsAudioProcesor::setStateInformation (const void*, int) {
    return;
}
void MuseSoundsAudioProcesor::processBlock (AudioBuffer<float>& buffer, MidiBuffer& midi) {
    process(buffer, midi);
}
void MuseSoundsAudioProcesor::processBlock (AudioBuffer<double>& buffer, MidiBuffer& midi) {
    process(buffer, midi);
}

template <typename Element>
void MuseSoundsAudioProcesor::process (AudioBuffer<Element>& buffer, MidiBuffer& midiMessages) {
    
    
    //TODO
    /*
     //synthesiser.renderNextBlock (buffer, midiMessages, 0, buffer.getNumSamples());
     void Synthesiser::processNextBlock (AudioBuffer<floatType>& outputAudio,
                                         const MidiBuffer& midiData,
                                         int startSample,
                                         int numSamples)
     {
         // must set the sample rate before using this!
         jassert (! exactlyEqual (sampleRate, 0.0));
         const int targetChannels = outputAudio.getNumChannels();

         auto midiIterator = midiData.findNextSamplePosition (startSample);

         bool firstEvent = true;

         const ScopedLock sl (lock);

         for (; numSamples > 0; ++midiIterator)
         {
             if (midiIterator == midiData.cend())
             {
                 if (targetChannels > 0)
                     renderVoices (outputAudio, startSample, numSamples);

                 return;
             }

             const auto metadata = *midiIterator;
             const int samplesToNextMidiMessage = metadata.samplePosition - startSample;
     */
}

// This creates new instances of the plugin..
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new MuseSoundsAudioProcesor();
}
