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
#include "MSELogger.h"

class MuseSoundsAudioProcessor final : public juce::AudioProcessor {
public:
    MuseSoundsAudioProcessor(MuseSamplerLibHandlerPtr libPtr, std::shared_ptr<ISamplerLib> samplerLib);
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
    String getInfo(String &header, MidiMessageMetadata &md);
    MuseSamplerLibHandlerPtr libPtr;
    RealTimeMuseSampler sampler;
    std::shared_ptr<InstrumentList> instrumentList = nullptr;
   static MSELogger LOGGER;
   JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MuseSoundsAudioProcessor)
};
#endif /* MuseSoundsAudioProcessor_h */
