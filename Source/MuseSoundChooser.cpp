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

#include <stdio.h>
#include "MuseSoundChooser.h"
#include "MuseSamplerResolver.h"
#include "ISamplerLib.h"
/**
 * Constructor
 */
MuseSoundChooser::MuseSoundChooser(std::shared_ptr<ISamplerLib> lib) : articulationSelector(ArrowListSelector("Selected Articulations" , "Available Articulations", ARTICULATION_NAMES))
{
    this->libPointer = lib;
    
    instrumentsByCategory = lib->getGroupedInstruments();
    
    //set up category chooser
    for(MuseSoundsPackage category : instrumentsByCategory.packages) {
        museSoundsPackageChooser.addItem(category.name, category.instId);
    }
    
    //set up package chooser -- when a package is chosen, update the
    //instrument list to show the instruments in the package
    museSoundsPackageChooser.onChange = [this] {
        updateInstrumentChooser();
    };
    
    //set up instrument chooser -- call listeners when the selected instrument changes
    instrumentChooser.onChange = [this] {
        const MuseSamplerInstrument selectedInstrument = getSelectedInstrument();
        for(InstrumentChangeListener *listener : listeners.getListeners()) {
            listener->onInstrumentChanged(selectedInstrument);
        }
    };
    
    //set up articulation slector - call listeners when the selected articulations change
    articulationSelector.onChange = [this] {
        const std::vector<Articulation> arts = getSelectedArticulations();
        for(InstrumentChangeListener *listener : listeners.getListeners()) {
            listener->onArticulationsChanged(arts);
        }
    };
    
    //set up muse sounds package chooser
    museSoundsPackageChooser.setSelectedItemIndex(0);

    
    //set up category label
    
    categoryLabel.setFont (juce::Font (16.0f, juce::Font::plain));
    categoryLabel.setText ("Muse Sounds Package", juce::dontSendNotification);
    categoryLabel.setJustificationType (juce::Justification::left);
  
    
    
    //set up instrument chooser label
    instrumentChooserLabel.setFont (juce::Font (16.0f, juce::Font::plain));
    instrumentChooserLabel.setText("Instrument",  juce::dontSendNotification);
    
    //set up instrument chooser
    updateInstrumentChooser();
    
    addAndMakeVisible(categoryLabel);
    addAndMakeVisible(instrumentChooserLabel);
    addAndMakeVisible(instrumentChooser);
    addAndMakeVisible(museSoundsPackageChooser);
    addAndMakeVisible(articulationSelector);
}

/**
 * Adds an InstrumentChangedListener
 */
void MuseSoundChooser::addListener(InstrumentChangeListener *listener) {
    listeners.add(listener);
}

/**
 * Removes an InstrumentChangedListener
 */
void MuseSoundChooser::removeListener(InstrumentChangeListener *listener) {
    listeners.remove(listener);
}

void MuseSoundChooser::setSelectedInstrument(MuseSamplerInstrument inst) {
}

void MuseSoundChooser::setArticulationSelected(Articulation art, bool selected) {
    
}

bool MuseSoundChooser::isArticulationSelected(Articulation art) const {
    
}

/**
 * Gets the currenty selected instrument
 */
const MuseSamplerInstrument MuseSoundChooser::getSelectedInstrument() {
    int selectedId = museSoundsPackageChooser.getSelectedId();
    InstrumentList list = instrumentsByCategory.packageToInstruments.at(selectedId);
    int instIdx = instrumentChooser.getSelectedItemIndex();
    return list[instIdx];
}

/**
 * Gets the current set of selected articulations
 */
const std::vector<Articulation> MuseSoundChooser::getSelectedArticulations() {
    std::vector<Articulation> result;
    for(int idx : articulationSelector.getSelectedIndexes()) {
        result.push_back(ARTICULATION_TYPES[idx]);
    }
    return result;
}

/**
 * Lay out the compoent.  The top portion of the component consists of
 * two fixed-size rows each containing a label and a combo box.  The first row
 * is to select the MuseSounds package, and the second row is to select the
 * instrument within that MuseSounds pckage.  The remainder
 * of the space is allocated to the articulation selector.
 */
void MuseSoundChooser::resized()
{
    int border = 0; //no border
    int chooserIndent = 200;
    int topButtonY = 0;
    //vertical space between the combo box rows
    int betweenVerticalSpace = 10;
    int rowHeight = 24;
    
    const int numItems = 2;
    juce::Label* labels[numItems] = {&categoryLabel, &instrumentChooserLabel};
    juce::ComboBox* comboBoxes[numItems] = {&museSoundsPackageChooser, &instrumentChooser};

    int currentY = topButtonY;
    for(int i = 0; i < numItems; i++) {
        juce::Label* label = labels[i];
        juce::ComboBox* cb = comboBoxes[i];
        
        label->setBounds (border, currentY, getWidth() - 20, rowHeight);
        cb->setBounds(chooserIndent, currentY, 150, rowHeight);
        currentY += rowHeight;
        currentY += betweenVerticalSpace;
    }
    
    currentY += betweenVerticalSpace;
    articulationSelector.setBounds(border, currentY, getWidth() - 20, getHeight() - currentY - border);
}

/**
 * Updates the instrument chooser when the selected MuseSounds package changes
 * to show the list of instruments in the newly selected MuseSounds package
 */
void MuseSoundChooser::updateInstrumentChooser() {
    int selectedId = museSoundsPackageChooser.getSelectedId();
    InstrumentList list = instrumentsByCategory.packageToInstruments.at(selectedId);
    instrumentChooser.clear(juce::dontSendNotification);
    for(MuseSamplerInstrument inst : list) {
        instrumentChooser.addItem(inst.instrumentName, inst.instrumentId);
    }
    instrumentChooser.setSelectedItemIndex(0);
}
