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

#ifndef MuseSoundChooser_h
#define MuseSoundChooser_h
#include "ArticulationType.h"
#include "ArrowListSelector.h"
#include <JuceHeader.h>
#include "libhandler.h"
#include "MuseSamplerInstrument.h"
#include "InstrumentChangeListener.h"
#include "ISamplerLib.h"

static StringArray determineArticulationNames()  {
    StringArray result;
    for(Articulation art : ARTICULATION_TYPES) {
        result.add(art.name);
    }
    return result;
}
static StringArray ARTICULATION_NAMES = determineArticulationNames();


/**
 * UI component that allows the user to select a MuseSounds instrument
 * and a set of articulations for the instrument
 */
class MuseSoundChooser : public juce::Component {
public:
    
    MuseSoundChooser(std::shared_ptr<ISamplerLib> lib);
    /**
     * Gets the currently selected instrument
     */
    const MuseSamplerInstrument getSelectedInstrument();
    
    /**
     * Gets the currently selected articulations
     */
    const std::vector<Articulation> getSelectedArticulations();

    void setSelectedInstrument(MuseSamplerInstrument inst);
    
    void setArticulationSelected(Articulation art, bool selected);
    
    bool isArticulationSelected(Articulation art) const;
    
    /**
     * Callback to perform the layout for the component
     */
    void resized() override;
    
    /**
     * Adds an InstrumentChangeListener
     */
    void addListener(InstrumentChangeListener *listener);
    
    /**
     * Removes an InstrumentChangeListener
     */
    void removeListener(InstrumentChangeListener *listener);
  
private:
    juce::ComboBox museSoundsPackageChooser;
    juce::ComboBox instrumentChooser;
    juce::Label categoryLabel;
    juce::Label instrumentChooserLabel;
    ArrowListSelector articulationSelector;
    std::shared_ptr<ISamplerLib> libPointer = nullptr;
    InstrumentGroupings instrumentsByCategory;
    ListenerList<InstrumentChangeListener> listeners;
    void updateInstrumentChooser();
    
};

#endif /* MuseSoundChooser_h */
