//
//  MuseSoundsAudioProcessor.h
//  MUSE_SOUNDS_EXPLORER
//
//  Created by Jeff Hagelberg on 1/5/24.
//

#ifndef MuseSoundsAudioProcessor_h
#define MuseSoundsAudioProcessor_h

#include <JuceHeader.h>
#include "MuseSamplerInstrument.h"

class MuseSoundsAudioProcesor final : public juce::AudioProcessor {
public:
    MuseSoundsAudioProcesor();
    void releaseResources() override;
    
    //plugin settings
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
    bool hasEditor() const override;
    const String getName() const override;
    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;
    double getTailLengthSeconds() const override;
    
    //program  information
    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram (int) override;
    const String getProgramName (int) override;
    void changeProgramName (int, const String&) override;
    
    //state information
    void getStateInformation (MemoryBlock&) override;
    void setStateInformation (const void*, int) override;
    
    //audio processing
    void prepareToPlay (double sampleRate, int) override;
    juce::AudioProcessorEditor* createEditor() override;
    void processBlock (juce::AudioBuffer<float>& buffer, MidiBuffer& midi) override;
    void processBlock (juce::AudioBuffer<double>& buffer, MidiBuffer& midi) override;
private:
    template <typename Element>
    void process (juce::AudioBuffer<Element>& buffer, juce::MidiBuffer& midiMessages);
    std::shared_ptr<InstrumentList> instrumentList = nullptr;
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MuseSoundsAudioProcesor)
};
#endif /* MuseSoundsAudioProcessor_h */
