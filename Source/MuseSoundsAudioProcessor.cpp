//
//  MuseSoundsAudioProcessor.cpp
//  MUSE_SOUNDS_EXPLORER
//
//  Created by Jeff Hagelberg on 1/5/24.
//

#include "MuseSoundsAudioProcessor.h"
#include "MuseSamplerResolver.h"
#include "Utilities.h"
#include "DefaultSamplerLib.h"
#include <JuceHeader.h>
#include "MuseSoundsExplorerWindow.h"

/*static*/ MSELogger MuseSoundsAudioProcessor::LOGGER = MSELogger("MuseSoundsAudioProcessor", LogLevel::FINE);

/*static*/ MSELogger MuseSoundsAudioProcessor::ArticulationChangedListener::LOGGER = MSELogger("MuseSoundsAudioProcessor::ArticulationChangedListener", LogLevel::FINE);

/*static*/ MSELogger MuseSoundsAudioProcessor::SelectedInstrumentChangedListener::LOGGER = MSELogger("MuseSoundsAudioProcessor::SelectedInstrumentChangedListener", LogLevel::FINE);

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
        //identifier is used as an xml element an cannot contain spaces
        parameters(*this, nullptr, juce::Identifier("MuseSoundsPlugin"), createParameterLayout()) {
    
    LOGGER.finest("Entering MuseSoundsAudioProcessor constructor");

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
            
    this->
    LOGGER.finest("Exiting MuseSoundsAudioProcessor constructor");
}

AudioProcessorValueTreeState::ParameterLayout MuseSoundsAudioProcessor::createParameterLayout() const {
    
    AudioProcessorValueTreeState::ParameterLayout layout;
    int minInstId = -1;
    int maxInstId = -1;
    for(const MuseSamplerInstrument & inst : *instrumentList) {
        int id = inst.instrumentId;
        if (minInstId == -1) {
            minInstId = id;
        }
        if (maxInstId == -1) {
            maxInstId = id;
        }
        if (id > maxInstId) {
            maxInstId = id;
        }
        if (id < minInstId) {
            minInstId = id;
        }
    }
    

    layout.add(std::make_unique<juce::AudioParameterInt>(SELECTED_INST_PARAM_ID /* parameter id*/ ,
                                                         "Selected Instrument", /* display name */
                                                         minInstId, /* min value */
                                                         maxInstId, /* max value*/
                                                         minInstId)); /* default value*/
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
}

void MuseSoundsAudioProcessor::prepareToPlay (double sampleRate, int expectedSamplesPerBlock) {
    LOGGER.finest("Entering prepareToPlay");
    
    sampler.setCurrentPlaybackSampleRate(2, expectedSamplesPerBlock, sampleRate);
    LOGGER.finest("Exiting prepareToPlay");
}

bool MuseSoundsAudioProcessor::supportsDoublePrecisionProcessing() const {
    return false;
}



//called after playback has stopped
void MuseSoundsAudioProcessor::releaseResources() {
    LOGGER.finest("Calling releaseResources");
}


bool MuseSoundsAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const  {
    LOGGER.finest("Checking if layout supported:");
    int nInputBuses = layouts.inputBuses.size();
    int nOutputBuses = layouts.outputBuses.size();
    LOGGER.finest("Input Buses: " + String(nInputBuses));
    LOGGER.finest("Output Buses: " + String(nOutputBuses));
            
    LOGGER.finest("Main Output Channels: " + String(layouts.getMainOutputChannels()));
    LOGGER.finest("Main Input Channels: " + String(layouts.getMainInputChannels()));
        
    for(int i = 0; i < nInputBuses; i++) {
        int nChannels = layouts.getNumChannels(true, i);
        LOGGER.finest("Channels for input bus " + String(i) + ": " + String(nChannels));
    }

    for(int i = 0; i < nOutputBuses; i++) {
        int nChannels = layouts.getNumChannels(false, i);
        LOGGER.finest("Channels for input bus " + String(i) + ": " + String(nChannels));
    }

        
    bool isMonoOutput = layouts.getMainOutputChannelSet() == AudioChannelSet::mono();
    bool isStereoOutput = layouts.getMainOutputChannelSet() == AudioChannelSet::stereo();
    bool isMonoInput = layouts.getMainInputChannelSet() == AudioChannelSet::mono();
    bool isStereoInput = layouts.getMainInputChannelSet() == AudioChannelSet::stereo();
    
    bool isFivePointOne = layouts.getMainOutputChannelSet() == AudioChannelSet::create5point1();

    LOGGER.finest(String("MonoInput: ") + mse::toString(isMonoInput));
    LOGGER.finest(String("StereoInput: ") + mse::toString(isStereoInput));
    LOGGER.finest(String("MonoOutput: ") + mse::toString(isMonoOutput));
    LOGGER.finest(String("StereoOutput: ") + mse::toString(isStereoOutput));
    LOGGER.finest(String("5.1: ") + mse::toString(isFivePointOne));

    if ((isMonoInput && isMonoOutput) || (isStereoInput && isStereoOutput)) {
        LOGGER.finest("Returning true");
        return true;
    }
    LOGGER.finest("Returning false");
    return false;
    
    if (layouts.inputBuses.size() != 1) {
        LOGGER.finest("Returning false");
        return false;
    }
    LOGGER.finest("Returning true");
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
    LOGGER.info("MuseSoundsAudioProcessor::onInstrumentChanged called (callback from UI)");
    LOGGER.info("Selected instrument: " + newInst.instrumentName);

    //do not update param:
    //(1) we don't want that anyways
    RangedAudioParameter* param = parameters.getParameter(SELECTED_INST_PARAM_ID);
    AudioParameterInt* intParam = dynamic_cast<AudioParameterInt*>(param);
    *intParam = newInst.instrumentId; //this appears to update the sampler
    LOGGER.info("Notifying sampler of newly selected instrument");

    sampler.onInstrumentChanged(newInst);
}

//callback from UI
void MuseSoundsAudioProcessor::onArticulationsChanged(const std::unordered_set<Articulation> &articulations) {
    LOGGER.info("MuseSoundsAudioProcessor::onArticulationsChanged called (callback from UI)");
    for(Articulation art : ARTICULATION_TYPES) {
        bool isSet = articulations.find(art) != articulations.end();
        String paramName = getArticulationParameterId(art);
        LOGGER.info(art.displayName + " (param=" + paramName +"):" + (isSet ? "set" : "unset"));
        RangedAudioParameter* param = parameters.getParameter(paramName);
        AudioParameterBool* boolParam = dynamic_cast<AudioParameterBool*>(param);
        *boolParam = isSet;
        LOGGER.info("new value of " + paramName + " = " + String(boolParam->get() ? "true" : "false"));
    }
    LOGGER.info("Propagating updated articulations to sammpler");
    sampler.onArticulationsChanged(articulations);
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
    return 1;
}

const String MuseSoundsAudioProcessor::getProgramName (int index) {
//    MuseSamplerInstrument inst = instrumentList->at(index);
//    return inst.instrumentPackageName + ": " + inst.instrumentName;
    return "Default";
}

int MuseSoundsAudioProcessor::getCurrentProgram() {
    return 0;
}
                                                      
void MuseSoundsAudioProcessor::setCurrentProgram (int program) {
    //MuseSamplerInstrument instrument = instrumentList->at(program);
    //sampler.onInstrumentChanged(instrument);
}

void MuseSoundsAudioProcessor::changeProgramName (int, const String&) {
    return;
}
                                                      
//state information
void MuseSoundsAudioProcessor::getStateInformation (MemoryBlock& destData) {
    auto state = parameters.copyState();
    std::unique_ptr<juce::XmlElement> xml (state.createXml());
    LOGGER.fine("Setting state information: " +xml->toString());
    copyXmlToBinary (*xml, destData);
}

void MuseSoundsAudioProcessor::setStateInformation (const void* data, int sizeInBytes) {
    LOGGER.fine("setStateInformation called.  Size=" + String(sizeInBytes));
    std::unique_ptr<juce::XmlElement> xmlState (getXmlFromBinary (data, sizeInBytes));
    if (xmlState.get() != nullptr) {
        LOGGER.fine("Parsed state info: " + xmlState->toString());
        if (xmlState->hasTagName (parameters.state.getType())) {
            LOGGER.fine("Setting state information " + xmlState->toString());
            parameters.replaceState (juce::ValueTree::fromXml (*xmlState));
        }
    }
    else {
        LOGGER.fine("xmlState.get() returned nullptr");
    }
}

/* static */ void MuseSoundsAudioProcessor::convertXmlToBinary (const XmlElement& xml, juce::MemoryBlock& destData)  {
    MemoryOutputStream out (destData, false);
    xml.writeTo (out, XmlElement::TextFormat().singleLine());
}

/* static */ std::unique_ptr<XmlElement> MuseSoundsAudioProcessor::convertBinaryToXml (const void* data, const int sizeInBytes)  {
    if (sizeInBytes > 0) {
        String xml = String::fromUTF8 (static_cast<const char*> (data), sizeInBytes);
        LOGGER.info("Converting xml " + xml);
        std::unique_ptr<XmlElement> result =  parseXML(xml);
        return result;
    }
    return {};
}

void MuseSoundsAudioProcessor::processBlock (AudioBuffer<float>& buffer, MidiBuffer& midi) {
    process(buffer, midi);;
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
    juce::AudioPlayHead* head = getPlayHead();
        sampler.renderNextBlock (head, audioBufferToFill, midiMessages, 0, audioBufferToFill.getNumSamples());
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
    LOGGER.info("parameterChanged: " + parameterId + "->" + enabledString);

    LOGGER.info("Notifying sampler of articulation change");
    processor->sampler.setArticulationEnabled(articulation, enabled);
    if(LOGGER.isFineEnabled()) {
        LOGGER.info("Current articulations in sampler:");
        for(Articulation art : ARTICULATION_TYPES) {
            if (processor->sampler.isArticulationEnabled(art)) {
                LOGGER.info(art.displayName + " is enabled");
            }
        }
    }
}

void MuseSoundsAudioProcessor::SelectedInstrumentChangedListener::parameterChanged (const String &parameterId, float newValue) {
    int instrumentId = juce::roundToInt(newValue);
    LOGGER.info("parameterChanged: " + parameterId + "->" + String(newValue));
    LOGGER.info("Selected instrumentId = " + instrumentId);

    LOGGER.info("Notifying sampler of instrument change");

    processor->sampler.setSelectedInstrumentId(instrumentId);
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
