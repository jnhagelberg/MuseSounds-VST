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
#include "RealTimeMuseSampler.h"
#include "ISamplerLib.h"

class MuseSoundsAudioProcesor final : public juce::AudioProcessor {
public:
    MuseSoundsAudioProcesor(std::shared_ptr<ISamplerLib> samplerLib);
    ~MuseSoundsAudioProcesor() override;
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
    void changeProgramName (int, const String&) override;
    const String getProgramName (int index) override;
    
    //state information
    void getStateInformation (MemoryBlock&) override;
    void setStateInformation (const void*, int) override;
    
    //audio processing
    void prepareToPlay (double sampleRate, int) override;
    juce::AudioProcessorEditor* createEditor() override;
    void processBlock (juce::AudioBuffer<float>& buffer, MidiBuffer& midi) override;
    //void processBlock (juce::AudioBuffer<double>& buffer, MidiBuffer& midi) override;
    bool supportsDoublePrecisionProcessing() const override;

    
private:
    template<class T>
    void process(juce::AudioBuffer<T>& buffer, MidiBuffer& midi);
    void log(const String &message) const;
    String getInfo(String &header, MidiMessageMetadata &md);
    std::shared_ptr<ISamplerLib> libHandler;
    RealTimeMuseSampler sampler;
    std::shared_ptr<InstrumentList> instrumentList = nullptr;
    FileLogger* logger = nullptr;
    juce::AudioProcessorValueTreeState parameters;
    
    // this represents the state of which keys on our on-screen keyboard are held
    // down. When the mouse is clicked on the keyboard component, this object also
    // generates midi messages for this, which we can pass on to our synth.
    std::shared_ptr<MidiKeyboardState> keyboardState = nullptr;

   JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MuseSoundsAudioProcesor)
};
#endif /* MuseSoundsAudioProcessor_h */
