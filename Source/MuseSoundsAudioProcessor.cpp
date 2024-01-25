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


/*static*/ MSELogger MuseSoundsAudioProcessor::LOGGER = MSELogger("MuseSoundsAudioProcessor", LogLevel::ERROR);

MuseSoundsAudioProcessor::MuseSoundsAudioProcessor(MuseSamplerLibHandlerPtr libPtr,
                                                 std::shared_ptr<ISamplerLib> samplerLib) :
        AudioProcessor (BusesProperties()
                .withInput("Input", AudioChannelSet::stereo(), true)
                .withOutput ("Output", AudioChannelSet::stereo(), true)),
        libPtr(libPtr),
        sampler(RealTimeMuseSampler(libPtr, samplerLib)) {
    
    LOGGER.finest("Entering MuseSoundsAudioProcesor constructor");

    instrumentList = std::make_shared<InstrumentList>(samplerLib->readInstrumentList());
    MuseSamplerInstrument randomInst = instrumentList->at(0);
    sampler.onInstrumentChanged(randomInst);
            
    //TODO: make sample lib pointer a Singleton
    //  this->addParameter(th)

    LOGGER.finest("Exiting MuseSoundsAudioProcesor constructor");
}


void MuseSoundsAudioProcessor::prepareToPlay (double sampleRate, int) {
    LOGGER.finest("Entering prepareToPlay");
//    sampler.setCurrentPlaybackSampleRate(sampleRate);
    LOGGER.finest("Exiting prepareToPlay");
}

bool MuseSoundsAudioProcessor::supportsDoublePrecisionProcessing() const {
 //   log("Calling supportsDoublePrecisionProcessing");
    return false;
}

//called after playback has stopped
void MuseSoundsAudioProcessor::releaseResources() {
    LOGGER.finest("Calling releaseResources");
}


bool MuseSoundsAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const  {
    LOGGER.info("Checking if layout supported:");
    int nInputBuses = layouts.inputBuses.size();
    int nOutputBuses = layouts.outputBuses.size();
    LOGGER.info("Input Buses: " + String(nInputBuses));
    LOGGER.info("Output Buses: " + String(nOutputBuses));
            
    LOGGER.info("Main Output Channels: " + String(layouts.getMainOutputChannels()));
    LOGGER.info("Main Input Channels: " + String(layouts.getMainInputChannels()));
        
    for(int i = 0; i < nInputBuses; i++) {
        int nChannels = layouts.getNumChannels(true, i);
        LOGGER.info("Channels for input bus " + String(i) + ": " + String(nChannels));
        
    }

    for(int i = 0; i < nOutputBuses; i++) {
        int nChannels = layouts.getNumChannels(false, i);
        LOGGER.info("Channels for input bus " + String(i) + ": " + String(nChannels));
    }

        
    bool isMonoOutput = layouts.getMainOutputChannelSet() == AudioChannelSet::mono();
    bool isStereoOutput = layouts.getMainOutputChannelSet() == AudioChannelSet::stereo();
    bool isMonoInput = layouts.getMainInputChannelSet() == AudioChannelSet::mono();
    bool isStereoInput = layouts.getMainInputChannelSet() == AudioChannelSet::stereo();
    
    bool isFivePointOne = layouts.getMainOutputChannelSet() == AudioChannelSet::create5point1();

    LOGGER.info(String("MonoInput: ") + mse::toString(isMonoInput));
    LOGGER.info(String("StereoInput: ") + mse::toString(isStereoInput));
    LOGGER.info(String("MonoOutput: ") + mse::toString(isMonoOutput));
    LOGGER.info(String("StereoOutput: ") + mse::toString(isStereoOutput));
    LOGGER.info(String("5.1: ") + mse::toString(isFivePointOne));

    if ((isMonoInput && isMonoOutput) || (isStereoInput && isStereoOutput)) {
        LOGGER.info("Returning true");
        return true;
    }
    LOGGER.info("Returning false");
    return false;
    
    if (layouts.inputBuses.size() != 1) {
        LOGGER.info("Returning false");
        return false;
    }
    LOGGER.info("Returning true");
    return true;
}
        


AudioProcessorEditor* MuseSoundsAudioProcessor::createEditor() {
  //  log("Calling createEditor");
    //TBD
    return nullptr;
}
bool MuseSoundsAudioProcessor::hasEditor() const {
    return false;
    //return true;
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
    LOGGER.info("Calling getNumPrograms");
    int result =  instrumentList->size();
    LOGGER.info("Exiting getNumPrograms");
    return result;
}

const String MuseSoundsAudioProcessor::getProgramName (int index) {
    MuseSamplerInstrument inst = instrumentList->at(index);
    return inst.instrumentPackageName + ": " + inst.instrumentName;
}

int MuseSoundsAudioProcessor::getCurrentProgram() {
    LOGGER.info("Calling getCurrentProgram");
    int result = 0;
    LOGGER.info("Exiting getCurrentProgram");
    return result;
    
}
void MuseSoundsAudioProcessor::setCurrentProgram (int) {
    return;
}

void MuseSoundsAudioProcessor::changeProgramName (int, const String&) {
    return;
}
//state information
void MuseSoundsAudioProcessor::getStateInformation (MemoryBlock&) {
    return;
}
void MuseSoundsAudioProcessor::setStateInformation (const void*, int) {
    return;
}

//void MuseSoundsAudioProcesor::processBlock(juce::AudioBuffer<double>& buffer, MidiBuffer& midi) {
//    return;
//}
void MuseSoundsAudioProcessor::processBlock (AudioBuffer<float>& buffer, MidiBuffer& midi) {
    LOGGER.info("Calling processBlock");
    process(buffer, midi);
    LOGGER.info("Existing processBlock");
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
    
    if (midiMessages.isEmpty()) {
        return;
    }
    
    int numMidiEvents = midiMessages.getNumEvents();
    int lastEventTime = midiMessages.getLastEventTime();
    int firstEventTime = midiMessages.getFirstEventTime();
    AudioPlayHead* head = getPlayHead();
    if (head != nullptr) {
        Optional< juce::AudioPlayHead::PositionInfo> posInfo = head->getPosition();
        
        LOGGER.info("NumEvents=" + String(numMidiEvents) + ", firstEventTime=" + String(firstEventTime) + ", lastEventTime=" + String(lastEventTime));
        if (posInfo.hasValue()) {
            juce::AudioPlayHead::PositionInfo info = *posInfo;
            Optional<double> bpm = info.getBpm();
            
            if (bpm.hasValue()) {
                LOGGER.info("BMP=" + String(*bpm));
                
            }
            
            Optional<uint64_t> timeInSamples = info.getTimeInSamples();
            if (timeInSamples.hasValue()) {
                LOGGER.info("Current Time In Samples=" + String(*timeInSamples));
            }
        }
    }
    int startSample = 0;
    MidiBufferIterator  testIt = midiMessages.findNextSamplePosition (startSample);
    if (testIt != midiMessages.end()) {
        MidiMessageMetadata testMeta = *testIt;
        String testMessage = "TestMessage";
        LOGGER.info(getInfo(testMessage, testMeta));
    }
    
    MidiBufferIterator firstIt = midiMessages.begin();
    if (firstIt != midiMessages.end()) {
        MidiMessageMetadata firstMeta = *firstIt;
        String firstMessage = "FirstMessage";
        LOGGER.info(getInfo(firstMessage, firstMeta));
    }
    
    if (firstIt != midiMessages.end()) {
        //find last message
        MidiMessageMetadata lastMeta = *firstIt;
        while(firstIt != midiMessages.end()) {
            lastMeta = *firstIt;
            firstIt++;
        }
        
        String lastMessage = "LastMessage";
        LOGGER.info(getInfo(lastMessage, lastMeta));
        
    }

    LOGGER.info("Num Samples: " + String(audioBufferToFill.getNumSamples()));


    sampler.renderNextBlock (head, audioBufferToFill, midiMessages, 0, audioBufferToFill.getNumSamples());
    
    //clear messages.  Any messages left in the buffer are assumed to be plugin output
    midiMessages.clear();
    
  
}

//Entry point for the Plugin
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
   
   MuseSamplerResolver resolver;
   resolver.init();
   MuseSamplerLibHandlerPtr handler =  resolver.getMuseSoundsLibPointer();
    std::shared_ptr<DefaultSamplerLib> lib = std::make_shared<DefaultSamplerLib>(handler);
    return new MuseSoundsAudioProcessor(handler, lib);
}
