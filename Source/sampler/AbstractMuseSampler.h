//
//  AbstractMuseSampler.h
//  MuseSoundsExplorer
//
//  Created by Jeff Hagelberg on 1/4/24.
//  Copyright © 2024 JUCE. All rights reserved.
//

#ifndef AbstractMuseSampler_h
#define AbstractMuseSampler_h

#include "libhandler.h"
#include <JuceHeader.h>
#include "MuseSamplerInstrument.h"
#include "InstrumentChangeListener.h"
#include "ISamplerLib.h"
#include "ArticulationType.h"
#include "../logger/MSELogger.h"
#include "RenderMode.h"

class AbstractMuseSampler : public InstrumentChangeListener {
public:
    
    AbstractMuseSampler(std::shared_ptr<ISamplerLib> lib);
    virtual ~AbstractMuseSampler() override;
    using samples_t = uint64_t;
    void renderNextBlock (const AudioPlayHead* playbackHead, juce::AudioBuffer< float > &outputAudio, const juce::MidiBuffer &inputMidi, int numSamplesToAdd);
    void renderNextBlock (const AudioPlayHead* playbackHead, juce::AudioBuffer<double> &outputAudio, const juce::MidiBuffer &inputMidi, int numSamplesToAdd);
    void setCurrentPlaybackSampleRate(int numChannels, int maxSamplesPerBlock, double sampleRate);
    void onInstrumentChanged (const MuseSamplerInstrument &newInst) override;
    void setSelectedInstrumentId(int instrumentId);
    void onArticulationsChanged(const std::unordered_set<Articulation> &articulations) override;
    bool isTrackInitialized() const;
    bool isSamplerInitialized() const;
    int getSelectedInstrumentId() const;
    void setArticulationEnabled(Articulation articulation, bool enabled);
    bool isArticulationEnabled(Articulation articulation) const;
    void setRenderMode(RenderMode renderMode);
    

protected:
    template<class T>
    void renderNextBlockInternal(const AudioPlayHead* playbackHead, juce::AudioBuffer<T> &outputAudio, const juce::MidiBuffer &inputMidi, int bufferStartSample, int numSamplesToAdd);
    void destroyCurrentSampler();
    virtual void handleMidiNoteOnNoteOff(const int sampleNumber, const juce::MidiMessage & message) = 0;
    virtual void handleSustainOnEvent(const int sampleNumber) = 0;
    virtual void handleSustainOffEvent(const int sampleNumber) = 0;
    virtual void processManualPlaybackPositionChange() = 0;
    void handleMidiEvent (const int sampleNumber, const MidiMessage& m);
    inline void renderSamples(juce::AudioBuffer<float> &outputAudio, int startSampleIncl, int endSampleExcl);
    inline int getSampleNumber(MidiBufferIterator &midiIt);
    inline void handleNextEvent(MidiBufferIterator &midiIt);
    inline void setCurrentArticulationFromInt64(uint64_t value);
    inline uint64_t getCurrentArticulationAsInt64() const;
    
    std::shared_ptr<ISamplerLib> m_samplerLib = nullptr;
    ms_MuseSampler m_sampler = nullptr;
    ms_Track m_track = nullptr;
    ms_OutputBuffer m_bus;
    double m_sampleRate = 0.0;
    int m_maxSamplesPerBlock = 0;
    int m_channels = 0;
    int m_bufferSize = RENDER_STEP;
    static constexpr int RENDER_STEP = 512;
    static constexpr int AUDIO_CHANNELS_COUNT = 2;
    int m_currentInstrumentId = -1;
    RenderMode m_renderMode = RenderMode::REALTIME;
    bool m_offlineModeStarted = false;
    ms_NoteArticulation m_selectedArticulations = ms_NoteArticulation_None;

    double m_beatsPerMinute = 80.0; //default until MIDI tempo received
    long long m_currentPosition = 0;
    long long m_samplesProcessed = 0;
    int m_timesig_numerator = 4;
    int m_timesig_denominator = 4;
    bool m_samplerInitialized=false;
    void setupTrack();
    void renderEventsAtCorrectTimes(juce::AudioBuffer<float> &outputAudio, const juce::MidiBuffer &inputMidi, int numSamplesToAdd);
    void renderEventsAtCurrentTime(juce::AudioBuffer<float> &outputAudio, const juce::MidiBuffer &inputMidi, int numSamplesToAdd);
    static MSELogger LOGGER;
    uint32 m_nextOfflinePosition = 0;
    bool m_isFirstOfflineCycle = true;

};

#endif /* AbstractMuseSampler_h */
