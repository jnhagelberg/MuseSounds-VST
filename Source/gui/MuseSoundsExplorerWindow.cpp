//
//  MuseSoundsExplorerWindow.cpp
//  MUSE_SOUNDS_EXPLORER
//
//  Created by Jeff Hagelberg on 1/16/24.
//

#include "MuseSoundsExplorerWindow.h"

MuseSoundsExplorerWindow::MuseSoundsExplorerWindow(std::optional<const MuseSamplerInstrument> selectedInst, const std::vector<const Articulation> selectedArticulations, std::shared_ptr<ISamplerLib> lib, MidiKeyboardState &state, const bool showAudioDisplay) :
keyboardState(state),
soundChooser(selectedInst, selectedArticulations, lib),
showAudioDisplay(showAudioDisplay)
{

    addAndMakeVisible(soundChooser);
    addAndMakeVisible(keyboardComponent);
    if (showAudioDisplay) {
        addAndMakeVisible(liveAudioDisplayComp);
    }
    setOpaque (true);
    setSize (640, 480);
}


MuseSoundsExplorerWindow::~MuseSoundsExplorerWindow() {

}

//==============================================================================
void MuseSoundsExplorerWindow::paint (Graphics& g) {
    g.fillAll (mse::getUIColourIfAvailable (LookAndFeel_V4::ColourScheme::UIColour::windowBackground));
}

void MuseSoundsExplorerWindow::resized() {
    int border = 16;
    
    int currentY = border;
    int audioComponentHeight = 64;
    if (showAudioDisplay) {
        liveAudioDisplayComp.setBounds (8, currentY, getWidth() - 16, 64);
        currentY += audioComponentHeight + 10;
    }
    keyboardComponent .setBounds (8, currentY, getWidth() - 16, 64);
    currentY += audioComponentHeight;
    currentY += 20;
    soundChooser.setBounds(border, currentY, getWidth() - 16, getHeight() - currentY - border);

}

MuseSoundChooser & MuseSoundsExplorerWindow::getSoundChooser() {
    return soundChooser;
}

LiveScrollingAudioDisplay & MuseSoundsExplorerWindow::getLiveScrollingAudioDisplay() {
    return liveAudioDisplayComp;
}

