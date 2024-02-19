/*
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

#ifndef MuseSoundsExplorerWindow_h
#define MuseSoundsExplorerWindow_h

#include "../audio/MuseSoundsAudioSource.h"
#include "MuseSoundChooser.h"
#include "AudioLiveScrollingDisplay.h"
#include "UpdateAudioDisplayCallback.h"
#include <JuceHeader.h>
class MuseSoundsExplorerWindow final : public juce::Component
{
public:
    MuseSoundsExplorerWindow(std::optional<const MuseSamplerInstrument> selectedInst, const std::vector<const Articulation> selectedArticulations, std::shared_ptr<ISamplerLib> lib, MidiKeyboardState &state, const bool showAudioDisplay);

    ~MuseSoundsExplorerWindow() override;

    void paint (Graphics& g) override;
    
    void resized() override;

    MuseSoundChooser & getSoundChooser();

    LiveScrollingAudioDisplay & getLiveScrollingAudioDisplay();

private:
    
    //keyboard state.  Owned by MuseSoundsAudioSource
    MidiKeyboardState &keyboardState;
   
    MidiKeyboardComponent keyboardComponent  { keyboardState, MidiKeyboardComponent::horizontalKeyboard};

    MuseSoundChooser soundChooser;
    LiveScrollingAudioDisplay liveAudioDisplayComp;
    const bool showAudioDisplay;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MuseSoundsExplorerWindow)
    
};

#endif /* MuseSoundsExplorerWindow_h */
