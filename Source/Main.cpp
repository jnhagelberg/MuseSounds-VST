/*
 Entry point for the MuseSounds Explorer
 * Copyright (C) 2024 Jeffrey N. Hagelberg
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

#include <JuceHeader.h>
#include "MuseSamplerResolver.h"
#include "MuseSoundsExplorerWindow.h"
#include "libhandler.h"
#include "DefaultSamplerLib.h"


class SoundConfiguration {
public:
    MuseSamplerLibHandlerPtr libPtr;
    std::shared_ptr<DefaultSamplerLib> samplerLibPtr;
    AudioDeviceManager audioDeviceManager;
    MuseSoundsAudioSource synthAudioSource;
    AudioSourcePlayer audioSourcePlayer;

    static MuseSamplerLibHandlerPtr createPtr() {
        MuseSamplerResolver resolver;
        resolver.init();
        return resolver.getMuseSoundsLibPointer();
    }
    
    SoundConfiguration(MuseSamplerLibHandlerPtr libPtr, std::shared_ptr<DefaultSamplerLib> samplerLib) :
    libPtr(libPtr),
    samplerLibPtr(samplerLib),
    synthAudioSource(libPtr, samplerLib) {
        audioDeviceManager.initialise (0, 2, nullptr, true, {}, nullptr);
        audioSourcePlayer.setSource (&synthAudioSource);
   
        MidiInputCallback *cb = synthAudioSource.getMidiCollector();
        audioDeviceManager.addMidiInputDeviceCallback ({}, cb);
    }
    
    ~SoundConfiguration() {
        audioSourcePlayer.setSource (nullptr);
        audioDeviceManager.removeMidiInputDeviceCallback ({}, synthAudioSource.getMidiCollector());
    }
    
};

class Application : public juce::JUCEApplication {
public:
    //==============================================================================
    Application() = default;

    ~Application() override {
        if(callback != nullptr) {
            if (soundConfig != nullptr) {
                soundConfig->audioDeviceManager.removeAudioCallback (callback);
            }
            delete callback;
        }
    }
    const juce::String getApplicationName() override       { return "Muse Sounds Explorer"; }
    const juce::String getApplicationVersion() override    { return "1.0.0"; }

    void initialise (const juce::String&) override {
        std::optional<MuseSamplerInstrument> selectedInst;
        std::vector<const Articulation> arts;
        MuseSamplerResolver resolver;
        resolver.init();
        MuseSamplerLibHandlerPtr handler =  resolver.getMuseSoundsLibPointer();
         std::shared_ptr<DefaultSamplerLib> lib = std::make_shared<DefaultSamplerLib>(handler);
        soundConfig = std::make_shared<SoundConfiguration>(handler, lib);
        MuseSoundsExplorerWindow * window = new MuseSoundsExplorerWindow(selectedInst, arts, soundConfig->samplerLibPtr, soundConfig->synthAudioSource.getKeyboardState());
        
        //update the sampler when the selected instrument or
        //articulations change
        window->getSoundChooser().addListener(soundConfig->synthAudioSource.getSampler());
        
        callback = new  UpdateAudioDisplayCallback(soundConfig->audioSourcePlayer, window->getLiveScrollingAudioDisplay());
        soundConfig->audioDeviceManager.addAudioCallback (callback);
        
        mainWindow.reset (new MainWindow ("Muse Sounds Explorer", window, *this));
    }

    void shutdown() override                         { mainWindow = nullptr; }

private:
    class MainWindow : public juce::DocumentWindow {
    public:
        MainWindow (const juce::String& name, juce::Component* c, JUCEApplication& a)
            : DocumentWindow (name, juce::Desktop::getInstance().getDefaultLookAndFeel()
                                                                .findColour (ResizableWindow::backgroundColourId),
                              juce::DocumentWindow::allButtons),
              app (a)
        {
            setUsingNativeTitleBar (true);
            setContentOwned (c, true);

           #if JUCE_ANDROID || JUCE_IOS
            setFullScreen (true);
           #else
            setResizable (true, false);
            setResizeLimits (300, 250, 10000, 10000);
            centreWithSize (getWidth(), getHeight());
           #endif

            setVisible (true);
        }

        void closeButtonPressed() override {
            app.systemRequestedQuit();
        }

    private:
        JUCEApplication& app;

        //==============================================================================
        JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MainWindow)
    };

    std::unique_ptr<MainWindow> mainWindow;
    std::shared_ptr<SoundConfiguration> soundConfig = nullptr;
    UpdateAudioDisplayCallback * callback = nullptr;
};

//==============================================================================
START_JUCE_APPLICATION (Application)
