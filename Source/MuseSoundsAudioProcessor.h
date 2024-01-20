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
#include "AudioPluginWindow.h"

class MuseSoundsAudioProcessor final : public juce::AudioProcessor, public InstrumentChangeListener {
public:
    MuseSoundsAudioProcessor(std::shared_ptr<ISamplerLib> samplerLib);
    ~MuseSoundsAudioProcessor() override;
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

    //callbacks from UI
    void onInstrumentChanged (const MuseSamplerInstrument &newInst) override;
    
    void onArticulationsChanged(const std::unordered_set<Articulation> &articulations) override;
private:
    friend class ArticulationChangedListener;
    friend class SelectedInstrumentChangedListener;
    template<class T>
    void process(juce::AudioBuffer<T>& buffer, MidiBuffer& midi);
    String getInfo(String &header, MidiMessageMetadata &md);
    std::shared_ptr<ISamplerLib> libHandler;
    RealTimeMuseSampler sampler;
    std::shared_ptr<InstrumentList> instrumentList = nullptr;
    juce::AudioProcessorValueTreeState parameters;
    
    // this represents the state of which keys on our on-screen keyboard are held
    // down. When the mouse is clicked on the keyboard component, this object also
    // generates midi messages for this, which we can pass on to our synth.
    MidiKeyboardState keyboardState;
    
    //listeners that were created.  We need to store them in order to
    //properly destroy them when we're done
    std::vector<AudioProcessorValueTreeState::Listener*> listeners;
    
    //AudioPluginWindow *pluginWindow = nullptr;
    static const String SELECTED_INST_PARAM_ID;
    inline static String getArticulationParameterId(const Articulation& art);
    AudioProcessorValueTreeState::ParameterLayout createParameterLayout() const;
    const MuseSamplerInstrument & lookupInstrument(int instrumentId) const;
    static void convertXmlToBinary (const XmlElement& xml, juce::MemoryBlock& destData);
    static std::unique_ptr<XmlElement> convertBinaryToXml (const void* data, const int sizeInBytes);

    static MSELogger LOGGER;

    class ArticulationChangedListener : public AudioProcessorValueTreeState::Listener {
    public:
        ArticulationChangedListener(MuseSoundsAudioProcessor* processor, Articulation art);
        //new value should be used since it is not guaranteed to be available
        //via getRawParameterValue() or getParameter()
        void parameterChanged (const String &parameterId, float newValue) override;
    private:
        MuseSoundsAudioProcessor * processor;
        const Articulation articulation;
        static MSELogger LOGGER;
    };
    class SelectedInstrumentChangedListener : public AudioProcessorValueTreeState::Listener {
    public:
        SelectedInstrumentChangedListener(MuseSoundsAudioProcessor* processor);
        void parameterChanged (const String &parameterId, float newValue) override;
    private:
        MuseSoundsAudioProcessor * processor;
        static MSELogger LOGGER;
    };

   JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MuseSoundsAudioProcessor)
};
#endif /* MuseSoundsAudioProcessor_h */
