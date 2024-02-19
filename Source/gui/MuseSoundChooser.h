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
#include "../sampler/ArticulationType.h"
#include "../sampler/MuseSamplerInstrument.h"
#include "../sampler/InstrumentChangeListener.h"
#include "../sampler/ISamplerLib.h"
#include "ArrowListSelector.h"
#include <JuceHeader.h>



/**
 * UI component that allows the user to select a MuseSounds instrument
 * and a set of articulations for the instrument
 */
class MuseSoundChooser : public juce::Component {
public:
    using ArticulationHashMap = HashMap<Articulation, unsigned int, ArticulationHashGeneration>;
    
    MuseSoundChooser(std::optional<const MuseSamplerInstrument> selectedInst, const std::vector<const Articulation> selectedArticulations, std::shared_ptr<ISamplerLib> lib);
    /**
     * Gets the currently selected instrument
     */
    const MuseSamplerInstrument getSelectedInstrument() const;
    
    /**
     * Gets the currently selected articulations
     */
    const std::unordered_set<Articulation> getSelectedArticulations() const;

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

    void readInstrumentInformation();
    void updateInstrumentChooser();
    juce::ComboBox m_museSoundsPackageChooser;
    juce::ComboBox m_instrumentChooser;
    juce::Label m_categoryLabel;
    juce::Label m_instrumentChooserLabel;
    ArrowListSelector m_articulationSelector;
    std::shared_ptr<ISamplerLib> m_libPointer = nullptr;
    ListenerList<InstrumentChangeListener> m_listenerList;
    static StringArray determineArticulationNames();
    static std::shared_ptr<ArticulationHashMap> buildArticulationsMap();
    //instrument information
    HashMap<String, int> m_instrumentPackageNameToIndex;
    std::vector<const MuseSoundsPackage> m_packages;
    std::unordered_map<int, InstrumentList> m_packageToInstruments;
    static const std::shared_ptr<const ArticulationHashMap> ARTICULATION_TO_INDEX;
    static const StringArray ARTICULATION_NAMES;
    
};

#endif /* MuseSoundChooser_h */
