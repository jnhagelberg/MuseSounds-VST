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
#include "MSELogger.h"

class AbstractMuseSampler : public InstrumentChangeListener {
public:
    AbstractMuseSampler(std::shared_ptr<ISamplerLib> lib);
    virtual ~AbstractMuseSampler() override;
    using samples_t = uint64_t;
    void renderNextBlock (const AudioPlayHead* playbackHead, juce::AudioBuffer< float > &outputAudio, const juce::MidiBuffer &inputMidi, int bufferStartSample, int numSamplesToAdd);
    void renderNextBlock (const AudioPlayHead* playbackHead, juce::AudioBuffer<double> &outputAudio, const juce::MidiBuffer &inputMidi, int bufferStartSample, int numSamplesToAdd);
    void setCurrentPlaybackSampleRate(int numChannels, int expectedSamplesPerBlock, double sampleRate);
    void onInstrumentChanged (const MuseSamplerInstrument &newInst) override;
    void setSelectedInstrumentId(int instrumentId);
    void onArticulationsChanged(const std::unordered_set<Articulation> &articulations) override;
    bool isTrackInitialized() const;
    bool isSamplerInitialized() const;
    int getSelectedInstrumentId() const;
    void setArticulationEnabled(Articulation articulation, bool enabled);
    bool isArticulationEnabled(Articulation articulation) const;
protected:
    template<class T>
    void renderNextBlockInternal(const AudioPlayHead* playbackHead, juce::AudioBuffer<T> &outputAudio, const juce::MidiBuffer &inputMidi, int bufferStartSample, int numSamplesToAdd);
                                 
    virtual void handleMidiNoteOnNoteOff(const AudioPlayHead* playHead, const int sampleNumber, const juce::MidiMessage & message) = 0;
    virtual void handleSustainOnEvent(const int sampleNumber) = 0;
    virtual void handleSustainOffEvent(const int sampleNumber) = 0;
    virtual void processManualPlaybackPositionChange() = 0;
    std::shared_ptr<ISamplerLib> m_samplerLib = nullptr;
    ms_MuseSampler m_sampler = nullptr;
    ms_Track m_track = nullptr;
    ms_OutputBuffer m_bus;
    double m_sampleRate = 0.0;
    int m_bufferSize = RENDER_STEP;
    static constexpr int RENDER_STEP = 512;
    static constexpr int AUDIO_CHANNELS_COUNT = 2;
    int m_currentInstrumentId = -1;
    ms_NoteArticulation m_selectedArticulations = ms_NoteArticulation_None;
    std::array<float*, 2> m_internalBuffer;
    std::vector<float> m_leftChannel;
    std::vector<float> m_rightChannel;
    double m_beatsPerMinute = 80.0; //default until MIDI tempo received
    long long m_currentPosition = 0;
    void setBufferSize(int size);
    
    void extractOutputSamples(int startSample, int samples, AudioBuffer<float> &outputAudio);
    void handleMidiEvent (const AudioPlayHead* playbackHead, const int sampleNumber, const MidiMessage& m);
    int m_timesig_numerator = 4;
    int m_timesig_denominator = 4;
    bool m_samplerInitialized=false;
    void setupTrack();
    inline void renderSamples(juce::AudioBuffer<float> &outputAudio, int startSampleIncl, int endSampleExcl);
    inline int getSampleNumber(MidiBufferIterator &midiIt);
    inline void handleNextEvent(MidiBufferIterator &midiIt);
    inline void setCurrentArticulationFromInt64(uint64_t value);
    inline uint64_t getCurrentArticulationAsInt64() const;
    static MSELogger LOGGER;
    inline int samplesToMicroSeconds(int samples) const;

};

#endif /* AbstractMuseSampler_h */
