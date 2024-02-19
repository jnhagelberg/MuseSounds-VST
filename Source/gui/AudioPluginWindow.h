//
//  AudioPluginWindow.hpp
//  MUSE_SOUNDS_EXPLORER
//
//  Created by Jeff Hagelberg on 1/16/24.
//

#ifndef AudioPluginWindow_h
#define AudioPluginWindow_h

#include "MuseSoundsExplorerWindow.h"
#include <JuceHeader.h>
#include "midiviewer/MidiViewerComponent.h"
class AudioPluginWindow : public juce::AudioProcessorEditor {
public:
    AudioPluginWindow(std::optional<const MuseSamplerInstrument> selectedInst, const std::vector<const Articulation> &selectedArticulations, AudioProcessor& processor, std::shared_ptr<ISamplerLib> lib, MidiKeyboardState &state);
    void paint (Graphics& g) override;
    void resized() override;
    MuseSoundChooser & getSoundChooser();
    LiveScrollingAudioDisplay & getLiveScrollingAudioDisplay();
private:
    MuseSoundsExplorerWindow window;
    MidiViewerComponent viewerComponent;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (AudioPluginWindow)
};
#endif /* AudioPluginWindow_h */
