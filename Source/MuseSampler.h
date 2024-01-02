/*
 * Copyright (C) 2024 Jeffrey N. Hagelberg
 *
 * Based on Juce Synthesizer example
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 3 as
 * published by the Free Software Foundation.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */
#ifndef MuseSampler_h
#define MuseSampler_h

#include "libhandler.h"
#include <JuceHeader.h>
#include "MuseSamplerInstrument.h"
#include "InstrumentChangeListener.h"

using namespace std::chrono;
class MuseSampler: public InstrumentChangeListener {
public:
    MuseSampler(MuseSamplerLibHandlerPtr lib);
    ~MuseSampler();
    using samples_t = uint64_t;
    void renderNextBlock (AudioBuffer< float > &outputAudio, const MidiBuffer &inputMidi, int bufferStartSample, int numSamplesToAdd);
    void setCurrentPlaybackSampleRate(double sampleRate);
    //void setupSound(const MuseSamplerInstrument& instrument);
    void onInstrumentChanged (const MuseSamplerInstrument &newInst) override;
    void onArticulationsChanged(const std::vector<Articulation> &articulations) override;
    
    enum RenderingMode {
        //midi notes are played/stopped when we receive the NOTE ON/OFF
        //events, independent of the midi timestamps of the events
        REALTIME,
        
        //notes are played at the time indicated by the MIDI timestamp.
        NORMAL
    };
private:
    MuseSamplerLibHandlerPtr m_samplerLib = nullptr;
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
    void handleMidiEvent (const MidiMessage& m);
    int m_timesig_numerator = 4;
    int m_timesig_denominator = 4;
    RenderingMode m_renderingMode = RenderingMode::REALTIME;
    uint64_t m_samplesProcessedSinceLastNoteOn = 0;
    static constexpr int m_fadeInTimeMSec = 1000;
};

#endif /* MuseSampler_h */
