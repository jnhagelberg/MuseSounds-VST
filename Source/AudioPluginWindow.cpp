//
//  AudioPluginWindow.cpp
//  MUSE_SOUNDS_EXPLORER
//
//  Created by Jeff Hagelberg on 1/16/24.
//

#include "AudioPluginWindow.h"

AudioPluginWindow::AudioPluginWindow(std::optional<const MuseSamplerInstrument> selectedInst, const std::vector<const Articulation> &selectedArticulations, AudioProcessor& processor, std::shared_ptr<ISamplerLib> lib, MidiKeyboardState &state) :
    juce::AudioProcessorEditor(processor),
    window(selectedInst, selectedArticulations, lib, state) {
        
    addAndMakeVisible(window);
    setSize (640, 480);
}
void AudioPluginWindow::paint (Graphics& g) {
    g.fillAll (mse::getUIColourIfAvailable (LookAndFeel_V4::ColourScheme::UIColour::windowBackground));
}
void AudioPluginWindow::resized() {
    window.setBounds (0, 0, getWidth(), getHeight());
}

MuseSoundChooser & AudioPluginWindow::getSoundChooser() {
    return window.getSoundChooser();
}

LiveScrollingAudioDisplay & AudioPluginWindow::getLiveScrollingAudioDisplay() {
    return window.getLiveScrollingAudioDisplay();
}
