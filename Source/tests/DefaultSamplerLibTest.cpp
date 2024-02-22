//
//  MuseSoundsAudioProcessorTest.cpp
//  MuseSoundsExplorer
//
//  Created by Jeff Hagelberg on 1/7/24.
//

#include <stdio.h>

#include <JuceHeader.h>

#include "../sampler/DefaultSamplerLib.h"
#include "../plugin/MuseSoundsAudioProcessor.h"
#include "TestUtils.h"
#include <unistd.h>

class DefaultSamplerLibTest  : public juce::UnitTest
{
public:
    DefaultSamplerLibTest()  : juce::UnitTest ("Tests for DefaultSamplerLibTest") {}
    
    ~DefaultSamplerLibTest() override {
    }
    
    enum SetPositionLocation {
        NONE,
        BEFORE_ADD_NOTES,
        BETWEEN_NOTES_AND_FINALIZE,
        BETWEEN_FINALIZE_AND_RENDER
    };
    
    enum TimestampType {
        SAMPLES,
        MICROSECONDS,
        MILLISECONDS,
        HALF_MICROSECONDS,
        QUARTER_MICROSECONDS,
        HUNDREDTH_MICROSECONDS,
        CONSTANT_ONE,
        ALWAYS_ZERO,
        CONSTANT_LL_MAX,
        CONSTANT_LL_MIN
    };
    
    struct SetPositionOptions {
        
        SetPositionOptions(TimestampType m, SetPositionLocation l) :
        mode(m),
        location(l) {
            
        }
        SetPositionOptions() {
            
        }
        TimestampType mode;
        SetPositionLocation location;
    };
    
    SetPositionOptions DEFAULT_POSITION_OPTIONS = SetPositionOptions(TimestampType::SAMPLES, SetPositionLocation::NONE);
    

    
    void runTest() override
    {
        
        //the tests require a message manager to be present
        juce::MessageManager::getInstance();
        
        this->beginTest ("testBrokenOfflineRender");
        testBrokenOfflineRender();
        
        this->beginTest("testRealTimeRender");
        testRealTimeRenderUsingTimestampInSamples();
        testRealTimeRenderUsingTimestampInMilliSec();
        testRealTimeRenderUsingTimestampInMicroSec();
        
        this->beginTest("testTrueOfflineRender");
        testOfflineRenderUsingDifferentTimestampTypes();
 
        testRealTimeRenderWithSetPosition();
        
        juce::MessageManager::deleteInstance();
        DeletedAtShutdown::deleteAll();
    }
    
    
    //reproduces offline rendering issue seen in Logic Pro
    void testBrokenOfflineRender() {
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
        WaveFileRenderer renderer(file, lib, sampler, track, sampleRate, blockSize, msToRender, RenderMode::REALTIME, TimestampType::SAMPLES, DEFAULT_POSITION_OPTIONS);
        
        renderer.addNoteOnEventAtTimestamp(0,Note::C3);
        renderer.addNoteOffEventAtTimestamp(2000,Note::C3);
        renderer.addNoteOnEventAtTimestamp(2000,Note::D3);
        renderer.addNoteOffEventAtTimestamp(4000,Note::D3);

        while(renderer.hasMoreBlocks()) {
            renderer.writeNextBlock();
        }
    }
    
    void testOfflineRenderUsingDifferentTimestampTypes() {
        
        testOfflineRender(File("/tmp/testOfflineRenderSamples.wav"), TimestampType::SAMPLES, DEFAULT_POSITION_OPTIONS);
        
        testOfflineRender(File("/tmp/testOfflineRenderMilliSec.wav"), TimestampType::MILLISECONDS, DEFAULT_POSITION_OPTIONS);
  
        testOfflineRender(File("/tmp/testOfflineRenderMicroSec.wav"), TimestampType::MICROSECONDS, DEFAULT_POSITION_OPTIONS);
    
        testOfflineRender(File("/tmp/testOfflineRenderHalfMicroSec.wav"), TimestampType::HALF_MICROSECONDS, DEFAULT_POSITION_OPTIONS);
       
        testOfflineRender(File("/tmp/testOfflineRenderQuarterMicroSec.wav"), TimestampType::QUARTER_MICROSECONDS, DEFAULT_POSITION_OPTIONS);
      
        testOfflineRender(File("/tmp/testOfflineRenderHundredthMicroSec.wav"), TimestampType::HUNDREDTH_MICROSECONDS, DEFAULT_POSITION_OPTIONS);
        
        testOfflineRender(File("/tmp/testOfflineRenderUsingTimestampOne.wav"), TimestampType::CONSTANT_ONE, DEFAULT_POSITION_OPTIONS);
        
        testOfflineRender(File("/tmp/testOfflineRenderUsingTimestampZero.wav"), TimestampType::ALWAYS_ZERO, DEFAULT_POSITION_OPTIONS);
        
        testOfflineRender(File("/tmp/testOfflineRenderUsingTimestampLlMin.wav"), TimestampType::CONSTANT_LL_MIN, DEFAULT_POSITION_OPTIONS);
        
        testOfflineRender(File("/tmp/testOfflineRenderUsingTimestampLLMax.wav"), TimestampType::CONSTANT_LL_MAX, DEFAULT_POSITION_OPTIONS);
    }

    
    void testOfflineRender(const File &file, TimestampType mode, const SetPositionOptions &options) {
        file.deleteFile();
        std::shared_ptr<DefaultSamplerLib> lib = DefaultSamplerLib::getInstance();
      
        double sampleRate = 44100;
        int blockSize = 512;
        int grandPianoInstId = 167;
        int nChannels = 2;
        
        ms_MuseSampler sampler = lib->create();
        lib->initSampler(sampler, sampleRate, blockSize, nChannels);
        lib->setPlaying(sampler, true);
        ms_Track track = lib->addTrack(sampler, grandPianoInstId);
    
        file.deleteFile();
        unsigned long long msToRender = 5000;
        WaveFileRenderer renderer(file, lib, sampler, track, sampleRate, blockSize, msToRender, RenderMode::REALTIME, mode, options);
        
        renderer.addNoteOnEventAtTimestamp(0,Note::C3);
        renderer.addNoteOffEventAtTimestamp(2000,Note::C3);
        renderer.addNoteOnEventAtTimestamp(2000,Note::D3);
        renderer.addNoteOffEventAtTimestamp(4000,Note::D3);

        while(renderer.hasMoreBlocks()) {
            renderer.writeNextBlock();
        }
    }
    
    void testRealTimeRenderUsingTimestampInSamples() {
        File file("/tmp/testRealTimeRenderUsingTimestampInSamples.wav");
        testRealTimeRender(file, TimestampType::SAMPLES, DEFAULT_POSITION_OPTIONS);
    }
    
    void testRealTimeRenderUsingTimestampInMilliSec() {
        File file("/tmp/testRealTimeRenderUsingTimestampInMilliSec.wav");
        testRealTimeRender(file, TimestampType::MILLISECONDS, DEFAULT_POSITION_OPTIONS);
    }
    
    void testRealTimeRenderUsingTimestampInMicroSec() {
        File file("/tmp/testRealTimeRenderUsingTimestampInMicroSec.wav");
        testRealTimeRender(file, TimestampType::MICROSECONDS, DEFAULT_POSITION_OPTIONS);
    }
    
    void testRealTimeRenderWithSetPosition() {
        File f1("/tmp/realTimeRenderWithTimestamp1.wav");
        testRealTimeRender( f1, TimestampType::SAMPLES, SetPositionOptions(TimestampType::SAMPLES, SetPositionLocation::BEFORE_ADD_NOTES));
      
        File f2("/tmp/realTimeRenderWithTimestamp2.wav");
        testRealTimeRender(f2, TimestampType::MICROSECONDS, SetPositionOptions(TimestampType::MICROSECONDS, SetPositionLocation::BEFORE_ADD_NOTES));

        File f3("/tmp/realTimeRenderWithTimestamp3.wav");
        testRealTimeRender(f3, TimestampType::MILLISECONDS, SetPositionOptions(TimestampType::SAMPLES, SetPositionLocation::BEFORE_ADD_NOTES));
        
        File f4("/tmp/realTimeRenderWithTimestamp4.wav");
        testRealTimeRender(f4, TimestampType::MICROSECONDS, SetPositionOptions(TimestampType::SAMPLES, SetPositionLocation::BETWEEN_FINALIZE_AND_RENDER));
        
        File f5("/tmp/realTimeRenderWithTimestamp5.wav");
        testRealTimeRender(f5, TimestampType::MICROSECONDS, SetPositionOptions(TimestampType::SAMPLES, SetPositionLocation::BETWEEN_NOTES_AND_FINALIZE));
    }
    
    void testRealTimeRender(const File &file, const TimestampType mode, const SetPositionOptions &setPositionOptions) {
        file.deleteFile();
        std::shared_ptr<DefaultSamplerLib> lib = DefaultSamplerLib::getInstance();
      
        double sampleRate = 44100;
        int blockSize = 512;
        int grandPianoInstId = 167;
        int nChannels = 2;
        
        ms_MuseSampler sampler = lib->create();
        lib->initSampler(sampler, sampleRate, blockSize, nChannels);
        lib->setPlaying(sampler, true);
        ms_Track track = lib->addTrack(sampler, grandPianoInstId);
    
        unsigned long long msToRender = 5000;
        RealtimeWaveFileRenderer renderer(file, lib, sampler, track, sampleRate, blockSize, msToRender, RenderMode::REALTIME, mode, setPositionOptions);
        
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
        std::atomic<unsigned long long> m_currentPosition = 0;
        std::atomic<unsigned long long> m_currentIteration = 0;
        const double m_sampleRate;
        const unsigned long long m_totalIterations; // total iterations to perform
        const RenderMode m_renderMode;
        const TimestampType m_timestampMode;
        const SetPositionOptions m_setPositionOptions;
    public:
        
        WaveFileRenderer(const File &file, const std::shared_ptr<DefaultSamplerLib> lib, ms_MuseSampler sampler, ms_Track track, double sampleRate, int blockSize, unsigned long long totalMs,const RenderMode renderMode, const TimestampType tsMode,  const SetPositionOptions &setPositionOptions) :
        m_libPtr(lib),
        m_format(),
        m_writerPtr(m_format.createWriterFor (new FileOutputStream(file),
                                              sampleRate,
                                              m_numChannels,
                                              24,
                                              {},
                                              0)),
        m_sampler(sampler),
        m_track(track),
        m_blockSize(blockSize),
        m_sampleRate(sampleRate),
        m_totalIterations(getIteration(totalMs)),
        m_renderMode(renderMode),
        m_timestampMode(tsMode),
        m_setPositionOptions(setPositionOptions)
        {

        }
      
        
        bool hasMoreBlocks() {
            return m_currentIteration < m_totalIterations;
        }
                
        void writeNextBlock() {
            
            if (m_setPositionOptions.location == SetPositionLocation::BEFORE_ADD_NOTES) {
                m_libPtr->setCurrentPosition(m_sampler, getCurrentTimestamp(m_setPositionOptions.mode));
            }
            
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

            if (m_setPositionOptions.location == SetPositionLocation::BETWEEN_NOTES_AND_FINALIZE) {
                m_libPtr->setCurrentPosition(m_sampler,getCurrentTimestamp(m_setPositionOptions.mode));
            }
                                         
            m_libPtr->finalizeTrack(m_sampler, m_track);

            if (m_setPositionOptions.location == SetPositionLocation::BETWEEN_FINALIZE_AND_RENDER) {
                m_libPtr->setCurrentPosition(m_sampler,getCurrentTimestamp(m_setPositionOptions.mode));
            }

            juce::AudioBuffer<float> outputAudio(static_cast<int>(m_numChannels), m_blockSize);
            outputAudio.clear();
            ms_OutputBuffer bus;
            bus._num_channels = static_cast<int>(m_numChannels);
            float* buffer[2]; //we support at most 2 channels
            for(unsigned int i = 0; i < m_numChannels; i++) {
                buffer[i] = outputAudio.getWritePointer(static_cast<int>(i));
            }
            bus._channels = buffer;
            bus._num_data_pts = m_blockSize;
            
            if (m_renderMode == RenderMode::OFFLINE) {
                m_libPtr->startOfflineMode(m_sampler, m_sampleRate);
                m_libPtr->processOffline(m_sampler, bus);
                m_libPtr->stopOfflineMode(m_sampler);
            }
            else {
                m_libPtr->process(m_sampler, bus, getCurrentTimestamp(m_timestampMode));
            }
            m_writerPtr->writeFromAudioSampleBuffer(outputAudio, 0, m_blockSize);
            
            m_currentIteration++;
            m_currentPosition += m_blockSize;
        }
                                  
        long long getCurrentTimestamp(TimestampType mode) {
            if (mode == TimestampType::SAMPLES) {
                return m_currentPosition;
            }
            else if (mode == TimestampType::MICROSECONDS) {
                return std::llround(getCurrentTimestampMicroSec());
            }
            else if (mode == TimestampType::MILLISECONDS) {
                return round(getCurrentTimestampMs());
            }
            else if(mode == TimestampType::HALF_MICROSECONDS) {
                return llround(0.5 * getCurrentTimestampMicroSec());
            }
            else if(mode == TimestampType::QUARTER_MICROSECONDS) {
                return llround(.25 * getCurrentTimestampMicroSec());
            }
            else if(mode == TimestampType::HUNDREDTH_MICROSECONDS) {
                return llround(.01 * getCurrentTimestampMicroSec());
            }
            else if(mode == TimestampType::CONSTANT_ONE) {
                return 1;
            }
            else if(mode == TimestampType::CONSTANT_LL_MAX) {
                return LLONG_MAX;
            }
            else if(mode == TimestampType::CONSTANT_LL_MIN) {
                return LLONG_MIN;
            }
            else if(mode == TimestampType::ALWAYS_ZERO) {
                return 0;
            }
            return 0;
        }

        int round(double x) {
            return static_cast<int>(std::round(x));
        }
        
        double getCurrentTimestampMicroSec() {
            return m_currentPosition * 1E+6 / m_sampleRate;
          
        }
                                  
        double getCurrentTimestampMs() {
            return getCurrentTimestampMicroSec() / 1000;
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
        RealtimeWaveFileRenderer(const File &file, const std::shared_ptr<DefaultSamplerLib> lib, ms_MuseSampler sampler, ms_Track track, double sampleRate, int blockSize, unsigned long long totalMs, const RenderMode renderMode, const TimestampType tsMode, const SetPositionOptions & setPositionOptions) :
        WaveFileRenderer(file, lib, sampler, track, sampleRate, blockSize, totalMs, renderMode, tsMode, setPositionOptions) {
            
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

};
 
// Creating a static instance will automatically add the instance to the array
// returned by UnitTest::getAllTests(), so the test will be included when you call
// UnitTestRunner::runAllTests()

//static DefaultSamplerLibTest test;
