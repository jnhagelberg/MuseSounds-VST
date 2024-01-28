//
//  MuseSoundsAudioProcessorTest.cpp
//  MuseSoundsExplorer
//
//  Created by Jeff Hagelberg on 1/7/24.
//

#include <stdio.h>

#include <JuceHeader.h>

#include "DefaultSamplerLib.h"
#include "MuseSoundsAudioProcessor.h"
#include "TestUtils.h"
#include <unistd.h>

class DefaultSamplerLibTest  : public juce::UnitTest
{
public:
    DefaultSamplerLibTest()  : juce::UnitTest ("Tests for DefaultSamplerLibTest") {}
    
    ~DefaultSamplerLibTest() override {
    }
    
    void runTest() override
    {
        
        //the tests require a message manager to be present
        juce::MessageManager::getInstance();
        
        this->beginTest ("testOfflineRender");
        testOfflineRender();
        
        this->beginTest("testRealTimeRender");
        testRealTimeRender();
        
        juce::MessageManager::deleteInstance();
        DeletedAtShutdown::deleteAll();
    }
    
    void testOfflineRender() {
        std::shared_ptr<DefaultSamplerLib> lib = DefaultSamplerLib::getInstance();
      
        double sampleRate = 44100;
        int blockSize = 512;
        int grandPianoInstId = 167;
        int nChannels = 2;
        
        ms_MuseSampler sampler = lib->create();
        lib->initSampler(sampler, sampleRate, blockSize, nChannels);
        lib->setPlaying(sampler, true);
        ms_Track track = lib->addTrack(sampler, grandPianoInstId);
        File file("/tmp/testOfflineRender.wav");
        file.deleteFile();
        unsigned long long msToRender = 5000;
        WaveFileRenderer renderer(file, lib, sampler, track, sampleRate, blockSize, msToRender);
        
        renderer.addNoteOnEventAtTimestamp(0,Note::C3);
        renderer.addNoteOffEventAtTimestamp(2000,Note::C3);
        renderer.addNoteOnEventAtTimestamp(2000,Note::D3);
        renderer.addNoteOffEventAtTimestamp(4000,Note::D3);

        while(renderer.hasMoreBlocks()) {
            renderer.writeNextBlock();
        }
        
        
    }
    
    void testRealTimeRender() {
        std::shared_ptr<DefaultSamplerLib> lib = DefaultSamplerLib::getInstance();
      
        double sampleRate = 44100;
        int blockSize = 512;
        int grandPianoInstId = 167;
        int nChannels = 2;
        
        ms_MuseSampler sampler = lib->create();
        lib->initSampler(sampler, sampleRate, blockSize, nChannels);
        lib->setPlaying(sampler, true);
        ms_Track track = lib->addTrack(sampler, grandPianoInstId);
        File file("/tmp/testRealTimeRender.wav");
        file.deleteFile();
        unsigned long long msToRender = 5000;
        RealtimeWaveFileRenderer renderer(file, lib, sampler, track, sampleRate, blockSize, msToRender);
        
        renderer.addNoteOnEventAtTimestamp(0,Note::C3);
        renderer.addNoteOffEventAtTimestamp(2000,Note::C3);
        renderer.addNoteOnEventAtTimestamp(2000,Note::D3);
        renderer.addNoteOffEventAtTimestamp(4000,Note::D3);

        int blockDurationMs = static_cast<int>(blockSize * 1000 / sampleRate);
        renderer.startTimer(blockDurationMs);
        while(renderer.hasMoreBlocks()) {
            std::this_thread::sleep_for(std::chrono::milliseconds(500));
        }
        renderer.stopTimer();
        
    }
    
    class WaveFileRenderer {
    private:
        const unsigned int m_numChannels = 2;
        std::shared_ptr<DefaultSamplerLib> m_libPtr;
   //     FileOutputStream m_fileOutputStream;
        WavAudioFormat m_format;
        std::shared_ptr<AudioFormatWriter> m_writerPtr;

        ms_MuseSampler m_sampler;
    
        ms_Track m_track;
        juce::HashMap<unsigned long long, std::shared_ptr<std::vector<Note>>> m_noteOnEventsByTime;
        juce::HashMap<unsigned long long, std::shared_ptr<std::vector<Note>>> m_noteOffEventsByTime;
        const int m_blockSize;
        std::atomic<int> m_currentPosition = 0;
        std::atomic<int> m_currentIteration = 0;
        const double m_sampleRate;
        const unsigned long long m_totalIterations; // total iterations to perform
      
    public:
        
        WaveFileRenderer(File &file, const std::shared_ptr<DefaultSamplerLib> lib, ms_MuseSampler sampler, ms_Track track, double sampleRate, int blockSize, unsigned long long totalMs) :
        m_libPtr(lib),
        m_sampler(sampler),
        m_track(track),
//        m_fileOutputStream(File(file)),
        m_format(),
        m_writerPtr(m_format.createWriterFor (new FileOutputStream(file),
                                       sampleRate,
                                       m_numChannels,
                                       24,
                                       {},
                                       0)),
        m_blockSize(blockSize),
        m_sampleRate(sampleRate),
        m_totalIterations(getIteration(totalMs)) {

        }
        
        bool hasMoreBlocks() {
            return m_currentIteration < m_totalIterations;
        }
                
        void writeNextBlock() {
            uint8_t velo = 64;
            if (m_noteOnEventsByTime.contains(m_currentIteration)) {
                std::shared_ptr<std::vector<Note>> notesToTurnOn = m_noteOnEventsByTime[m_currentIteration];
                for(Note note : *notesToTurnOn) {
                    startNote(m_libPtr,  m_sampler, m_track, velo, note);
                }
            }
            
            if (m_noteOffEventsByTime.contains(m_currentIteration)) {
                std::shared_ptr<std::vector<Note>> notesToTurnOff = m_noteOffEventsByTime[m_currentIteration];
                for(Note note : *notesToTurnOff) {
                    stopNote(m_libPtr,  m_sampler, m_track, note);
                }
            }
            
            m_libPtr->finalizeTrack(m_sampler, m_track);
            
            juce::AudioBuffer<float> outputAudio(m_numChannels, m_blockSize);
            outputAudio.clear();
            ms_OutputBuffer bus;
            bus._num_channels = m_numChannels;
            float* buffer[2]; //we support at most 2 channels
            for(unsigned int i = 0; i < m_numChannels; i++) {
                buffer[i] = outputAudio.getWritePointer(i);
            }
            bus._channels = buffer;
            bus._num_data_pts = m_blockSize;
            
            m_libPtr->process(m_sampler, bus, m_currentPosition);
            m_writerPtr->writeFromAudioSampleBuffer(outputAudio, 0, m_blockSize);
            
            m_currentIteration++;
            m_currentPosition += m_blockSize;
        }
        
        void addNoteOnEventToIteration(unsigned long long iteration, Note note) {
            if (!m_noteOnEventsByTime.contains(iteration)) {
                m_noteOnEventsByTime.set(iteration, std::make_shared<std::vector<Note>>());
            }
            m_noteOnEventsByTime[iteration]->push_back(note);
        }
        
        void addNoteOffEventToIteration(unsigned long long iteration, Note note) {
            if (!m_noteOffEventsByTime.contains(iteration)) {
                m_noteOffEventsByTime.set(iteration, std::make_shared<std::vector<Note>>());
            }
            m_noteOffEventsByTime[iteration]->push_back(note);
        }
        
        void addNoteOnEventAtTimestamp(unsigned long long timestampMs, Note note) {
            addNoteOnEventToIteration(getIteration(timestampMs), note);
        }
        
        void addNoteOffEventAtTimestamp(unsigned long long timestampMs, Note note) {
            addNoteOffEventToIteration(getIteration(timestampMs), note);
        }
        
        unsigned long long getIteration(unsigned long long timestampMs) {
            return std::ceil(m_sampleRate*timestampMs/(1000.0 * m_blockSize));
        }
        
        void startNote(std::shared_ptr<DefaultSamplerLib> lib, ms_MuseSampler sampler, ms_Track track, uint8_t velo, Note note) {
            ms_AuditionStartNoteEvent_2 event;
            event._articulation = static_cast<ms_NoteArticulation>(0);
            event._pitch = note;
            event._dynamics =  (1.0f / 127.0f) * velo;
            lib->startAuditionNote(sampler, track, event);
        }

        void stopNote(std::shared_ptr<DefaultSamplerLib> lib, ms_MuseSampler sampler, ms_Track track, Note note) {
            ms_AuditionStopNoteEvent event;
            event._pitch = note;
            lib->stopAuditionNote(sampler, track, event);
        }
  
    };
    
    class RealtimeWaveFileRenderer : public WaveFileRenderer, public HighResolutionTimer {
    public:
        RealtimeWaveFileRenderer(File &file, const std::shared_ptr<DefaultSamplerLib> lib, ms_MuseSampler sampler, ms_Track track, double sampleRate, int blockSize, unsigned long long totalMs) :
        WaveFileRenderer(file, lib, sampler, track, sampleRate, blockSize, totalMs) {
            
        }
        
        void hiResTimerCallback () override {
            if(hasMoreBlocks()) {
                writeNextBlock();
            }
            else {
                stopTimer();
            }
        }
    };
    
    
    void testRenderOfflineMuseScoreStyle() {
        
    }

};
 
// Creating a static instance will automatically add the instance to the array
// returned by UnitTest::getAllTests(), so the test will be included when you call
// UnitTestRunner::runAllTests()

static DefaultSamplerLibTest test;
