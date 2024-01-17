//
//  MuseSoundsAudioProcessor.cpp
//  MUSE_SOUNDS_EXPLORER
//
//  Created by Jeff Hagelberg on 1/5/24.
//

#include <stdio.h>

#include "MuseSoundsAudioProcessor.h"
#include "MuseSamplerResolver.h"
#include "Utilities.h"
#include "DefaultSamplerLib.h"
#include <JuceHeader.h>
#include "MuseSoundsExplorerWindow.h"

/* static */ const String MuseSoundsAudioProcessor::SELECTED_INST_PARAM_ID = "selected_instrument_id";

inline /* static */ String MuseSoundsAudioProcessor::getArticulationParameterId(const Articulation& art) {
    return art.identifier + "_enabled";
}

MuseSoundsAudioProcessor::MuseSoundsAudioProcessor(std::shared_ptr<ISamplerLib> samplerLib) :
AudioProcessor (BusesProperties()
                .withInput("Input", AudioChannelSet::stereo(), true)
                .withOutput ("Output", AudioChannelSet::stereo(), true)),
        libHandler(samplerLib),
        sampler(RealTimeMuseSampler(samplerLib)),
        instrumentList(std::make_shared<InstrumentList>(samplerLib->readInstrumentList())),
        parameters(*this, nullptr, juce::Identifier("Muse Sounds Plugin"), createParameterLayout()) {
    
    log("Entering MuseSoundsAudioProcessor constructor");

    instrumentList = std::make_shared<InstrumentList>(samplerLib->readInstrumentList());
    
    MuseSamplerInstrument randomInst = instrumentList->at(0);
    sampler.onInstrumentChanged(randomInst);
    
    //set up callback to update sampler when parameters change
    SelectedInstrumentChangedListener * listener = new SelectedInstrumentChangedListener(this);
    parameters.addParameterListener(SELECTED_INST_PARAM_ID, listener);
    this->listeners.push_back(listener);
                                    
    for(auto i = 0; i < ARTICULATION_TYPES.size(); i++) {
        const Articulation articulation = ARTICULATION_TYPES[i];
        const String paramId = getArticulationParameterId(articulation);
        String paramName =  articulation.displayName + " Enabled";
        ArticulationChangedListener * artChangedListener = new ArticulationChangedListener(this, articulation);
        
        parameters.addParameterListener(paramId, artChangedListener);
        this->listeners.push_back(artChangedListener);
    }

        
    File logFile("/tmp/muses-sounds.log");
    logger = new FileLogger(logFile, "Hello!");
    Logger::setCurrentLogger(logger);
    log("Exiting MuseSoundsAudioProcessor constructor");
}

AudioProcessorValueTreeState::ParameterLayout MuseSoundsAudioProcessor::createParameterLayout() const {
    
    AudioProcessorValueTreeState::ParameterLayout layout;
   
    layout.add(std::make_unique<juce::AudioParameterInt>(SELECTED_INST_PARAM_ID /* parameter id*/ ,
                                                         "Selected Instrument", /* display name */
                                                         0, /* min value */
                                                         instrumentList->size() - 1, /* max value*/
                                                         0)); /* default value*/
    for(auto i = 0; i < ARTICULATION_TYPES.size(); i++) {
        const Articulation articulation = ARTICULATION_TYPES[i];
        const String paramId = getArticulationParameterId(articulation);
        String paramName =  articulation.displayName + " Enabled";
        
        layout.add(std::make_unique<juce::AudioParameterBool>(paramId /* parameter id*/ ,
                                                              paramName, /* display name */
                                                            false)); /* default value*/
    }

    return layout;
}


MuseSoundsAudioProcessor::~MuseSoundsAudioProcessor() {
    for(AudioProcessorValueTreeState::Listener *listener : listeners) {
        delete listener;
    }
    Logger::setCurrentLogger(nullptr);
    delete logger;
}

void MuseSoundsAudioProcessor::prepareToPlay (double sampleRate, int expectedSamplesPerBlock) {
    log("Entering prepareToPlay");
    
    sampler.setCurrentPlaybackSampleRate(2, expectedSamplesPerBlock, sampleRate);
    log("Exiting prepareToPlay");
}

bool MuseSoundsAudioProcessor::supportsDoublePrecisionProcessing() const {
 //   log("Calling supportsDoublePrecisionProcessing");
    return false;
}

void MuseSoundsAudioProcessor::log(const String& message) const {
    Logger::getCurrentLogger()->writeToLog(message);
}

//called after playback has stopped
void MuseSoundsAudioProcessor::releaseResources() {
    log("Calling releaseResources");
}


bool MuseSoundsAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const  {
    log("Checking if layout supported:");
    int nInputBuses = layouts.inputBuses.size();
    int nOutputBuses = layouts.outputBuses.size();
    log("Input Buses: " + String(nInputBuses));
    log("Output Buses: " + String(nOutputBuses));
            
    log("Main Output Channels: " + String(layouts.getMainOutputChannels()));
    log("Main Input Channels: " + String(layouts.getMainInputChannels()));
        
    for(int i = 0; i < nInputBuses; i++) {
        int nChannels = layouts.getNumChannels(true, i);
        log("Channels for input bus " + String(i) + ": " + String(nChannels));
        
    }

    for(int i = 0; i < nOutputBuses; i++) {
        int nChannels = layouts.getNumChannels(false, i);
        log("Channels for input bus " + String(i) + ": " + String(nChannels));
    }

        
    bool isMonoOutput = layouts.getMainOutputChannelSet() == AudioChannelSet::mono();
    bool isStereoOutput = layouts.getMainOutputChannelSet() == AudioChannelSet::stereo();
    bool isMonoInput = layouts.getMainInputChannelSet() == AudioChannelSet::mono();
    bool isStereoInput = layouts.getMainInputChannelSet() == AudioChannelSet::stereo();
    
    bool isFivePointOne = layouts.getMainOutputChannelSet() == AudioChannelSet::create5point1();

    log(String("MonoInput: ") + mse::toString(isMonoInput));
    log(String("StereoInput: ") + mse::toString(isStereoInput));
    log(String("MonoOutput: ") + mse::toString(isMonoOutput));
    log(String("StereoOutput: ") + mse::toString(isStereoOutput));
    log(String("5.1: ") + mse::toString(isFivePointOne));

    if ((isMonoInput && isMonoOutput) || (isStereoInput && isStereoOutput)) {
        log("Returning true");
        return true;
    }
    log("Returning false");
    return false;
    
    if (layouts.inputBuses.size() != 1) {
        log("Returning false");
        return false;
    }
    log("Returning true");
    return true;
}

AudioProcessorEditor* MuseSoundsAudioProcessor::createEditor() {
   // if ( pluginWindow == nullptr) {
    AudioPluginWindow * pluginWindow = new AudioPluginWindow(*this, libHandler, keyboardState);
        
    RangedAudioParameter* param = parameters.getParameter(SELECTED_INST_PARAM_ID);
    AudioParameterInt* intParam = dynamic_cast<AudioParameterInt*>(param);
    int selectedInstId = intParam->get();
    MuseSamplerInstrument inst = lookupInstrument(selectedInstId);
    //restore selected instrument id
    pluginWindow->getSoundChooser().setSelectedInstrument(inst);
    
    //restore selected articulations
    for( const Articulation & art : ARTICULATION_TYPES) {
        String paramId = getArticulationParameterId(art);
        RangedAudioParameter* artParam = parameters.getParameter(paramId);
        AudioParameterBool* boolParam = dynamic_cast<AudioParameterBool*>(artParam);
        bool selected = boolParam->get();
        pluginWindow->getSoundChooser().setArticulationSelected(art, selected);
    }
    
    pluginWindow->getSoundChooser().addListener(this);
    //}
    return pluginWindow;
}

const MuseSamplerInstrument & MuseSoundsAudioProcessor::lookupInstrument(int instrumentId) const {
    for(const MuseSamplerInstrument & inst : (*instrumentList)) {
        if (inst.instrumentId == instrumentId) {
            return inst;
        }
    }
    return instrumentList->at(0);
}



void MuseSoundsAudioProcessor::onInstrumentChanged (const MuseSamplerInstrument &newInst) {
    RangedAudioParameter* param = parameters.getParameter(SELECTED_INST_PARAM_ID);
}

void MuseSoundsAudioProcessor::onArticulationsChanged(const std::vector<Articulation> &articulations) {
    
}

                                                      
bool MuseSoundsAudioProcessor::hasEditor() const {
    return true;
}
                                                      
const juce::String MuseSoundsAudioProcessor::getName() const {
    return "Muse Sounds";
}
                                                      
bool MuseSoundsAudioProcessor::acceptsMidi() const {
    return true;
}
                                                      
bool MuseSoundsAudioProcessor::producesMidi() const {
    return false;
}
                                                      
bool MuseSoundsAudioProcessor::isMidiEffect() const {
    return false;
}
                                                      
double MuseSoundsAudioProcessor::getTailLengthSeconds() const {
    return 0.0;
}
                                                      
//program  information
int MuseSoundsAudioProcessor::getNumPrograms() {
    log("Calling getNumPrograms");
    int result =  instrumentList->size();
    log("Exiting getNumPrograms");
    return result;
}

const String MuseSoundsAudioProcessor::getProgramName (int index) {
    MuseSamplerInstrument inst = instrumentList->at(index);
    return inst.instrumentPackageName + ": " + inst.instrumentName;
}

int MuseSoundsAudioProcessor::getCurrentProgram() {
    log("Calling getCurrentProgram");
    int result = 0;
    log("Exiting getCurrentProgram");
    return result;
}
                                                      
void MuseSoundsAudioProcessor::setCurrentProgram (int program) {
    MuseSamplerInstrument instrument = instrumentList->at(program);
    sampler.onInstrumentChanged(instrument);
}

void MuseSoundsAudioProcessor::changeProgramName (int, const String&) {
    return;
}
                                                      
//state information
void MuseSoundsAudioProcessor::getStateInformation (MemoryBlock& destData) {
    auto state = parameters.copyState();
    std::unique_ptr<juce::XmlElement> xml (state.createXml());
    copyXmlToBinary (*xml, destData);
}
void MuseSoundsAudioProcessor::setStateInformation (const void* data, int sizeInBytes) {
    
    std::unique_ptr<juce::XmlElement> xmlState (getXmlFromBinary (data, sizeInBytes));
     
    if (xmlState.get() != nullptr) {
        if (xmlState->hasTagName (parameters.state.getType())) {
            parameters.replaceState (juce::ValueTree::fromXml (*xmlState));
        }
    }
}

void MuseSoundsAudioProcessor::processBlock (AudioBuffer<float>& buffer, MidiBuffer& midi) {
    //log("Calling processBlock");
    process(buffer, midi);
    //log("Existing processBlock");
    return;
}

String MuseSoundsAudioProcessor::getInfo(String &header, MidiMessageMetadata &md) {
    MidiMessage message = md.getMessage();
    String result = header + ": samplePosition=" + String(md.samplePosition) + ", timestamp=" + String(message.getTimeStamp());
    result += " Info:" + message.getDescription();
    return result;
}

template <typename Element>
void MuseSoundsAudioProcessor::process (AudioBuffer<Element>& audioBufferToFill, MidiBuffer& midiMessages) {
    
//    if (midiMessages.isEmpty()) {
//        return;
//    }
    
//    int numMidiEvents = midiMessages.getNumEvents();
//    int lastEventTime = midiMessages.getLastEventTime();
//    int firstEventTime = midiMessages.getFirstEventTime();
//    AudioPlayHead* head = getPlayHead();
//    if (head != nullptr) {
//        Optional< juce::AudioPlayHead::PositionInfo> posInfo = head->getPosition();
//        
//        Logger::getCurrentLogger()->writeToLog("NumEvents=" + String(numMidiEvents) + ", firstEventTime=" + String(firstEventTime) + ", lastEventTime=" + String(lastEventTime));
//        if (posInfo.hasValue()) {
//            juce::AudioPlayHead::PositionInfo info = *posInfo;
//            Optional<double> bpm = info.getBpm();
//            
//            if (bpm.hasValue()) {
//                Logger::getCurrentLogger()->writeToLog("BMP=" + String(*bpm));
//                
//            }
//            
//            Optional<uint64_t> timeInSamples = info.getTimeInSamples();
//            if (timeInSamples.hasValue()) {
//                Logger::getCurrentLogger()->writeToLog("Current Time In Samples=" + String(*timeInSamples));
//            }
//        }
//    }
    int startSample = 0;


//    Logger::getCurrentLogger()->writeToLog("Num Samples: " + String(audioBufferToFill.getNumSamples()));

    // pass these messages to the keyboard state so that it can update the component
    // to show on-screen which keys are being pressed on the physical midi keyboard.
    // This call will also add midi messages to the buffer which were generated by
    // the mouse-clicking on the on-screen keyboard.
    keyboardState.processNextMidiBuffer (midiMessages, 0, audioBufferToFill.getNumSamples(), true);
         
//    if(pluginWindow != nullptr && pluginWindow->isVisible()) {
        sampler.renderNextBlock (nullptr, audioBufferToFill, midiMessages, 0, audioBufferToFill.getNumSamples());
//    }
    
    //clear messages.  Any messages left in the buffer are assumed to be plugin output
    midiMessages.clear();
    
  
}

MuseSoundsAudioProcessor::SelectedInstrumentChangedListener::SelectedInstrumentChangedListener(MuseSoundsAudioProcessor * processor) :
processor(processor) {
    
}
MuseSoundsAudioProcessor::ArticulationChangedListener::ArticulationChangedListener(MuseSoundsAudioProcessor * processor, Articulation art) :
    processor(processor),
    articulation(art) {
}

void MuseSoundsAudioProcessor::ArticulationChangedListener::parameterChanged (const String &parameterId, float newValue) {
    bool enabled =  newValue >= 0.5f;
    String enabledString = enabled ? "true" : "false";
    Logger::getCurrentLogger()->writeToLog(articulation.displayName + "-> " + enabledString);
    processor->sampler.setArticulationEnabled(articulation, enabled);
}

void MuseSoundsAudioProcessor::SelectedInstrumentChangedListener::parameterChanged (const String &parameterId, float newValue) {
    int selectedIndex = juce::roundToInt(newValue);
   
    MuseSamplerInstrument instr = processor->instrumentList->at(selectedIndex);
    Logger::getCurrentLogger()->writeToLog("Selected Instrument -> " + instr.instrumentName);

    processor->sampler.onInstrumentChanged(instr);
}


//Entry point for the Plugin
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
   
    MuseSamplerResolver resolver;
    resolver.init();
    MuseSamplerLibHandlerPtr handler =  resolver.getMuseSoundsLibPointer();
    std::shared_ptr<DefaultSamplerLib> samplerLib = std::make_shared<DefaultSamplerLib>(handler);
    return new MuseSoundsAudioProcessor(samplerLib);
}
