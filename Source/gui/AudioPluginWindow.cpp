//
//  AudioPluginWindow.cpp
//  MUSE_SOUNDS_EXPLORER
//
//  Created by Jeff Hagelberg on 1/16/24.
//

#include "AudioPluginWindow.h"

AudioPluginWindow::AudioPluginWindow(std::optional<const MuseSamplerInstrument> selectedInst, const std::vector<const Articulation> &selectedArticulations, AudioProcessor& proc, std::shared_ptr<ISamplerLib> lib, MidiKeyboardState &state) :
    juce::AudioProcessorEditor(proc),
window(selectedInst, selectedArticulations, lib, state, false) {
    
    addAndMakeVisible(viewerComponent);
    addAndMakeVisible(window);
    setSize (640, 480);
    setResizable(true, true);
    
    //playback modes:
    // - Live - offline rendering not supported
    // - Captured - Note lengths are determined from previously captured events.  Events are captured during any playback.  Suitable for offline rendering
}

void AudioPluginWindow::paint (Graphics& g) {
    g.fillAll (mse::getUIColourIfAvailable (LookAndFeel_V4::ColourScheme::UIColour::windowBackground));
}
void AudioPluginWindow::resized() {
    //int viewerHeight = 64;
    int viewerHeight = static_cast<int>(.25 * getHeight());
    viewerComponent.setBounds(0, 0, getWidth(), viewerHeight);

    window.setBounds (0, viewerHeight, getWidth(), getHeight() - viewerHeight);
}

MuseSoundChooser & AudioPluginWindow::getSoundChooser() {
    return window.getSoundChooser();
}

LiveScrollingAudioDisplay & AudioPluginWindow::getLiveScrollingAudioDisplay() {
    return window.getLiveScrollingAudioDisplay();
}
