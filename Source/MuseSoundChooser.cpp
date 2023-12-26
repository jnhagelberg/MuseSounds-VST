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
#include "musesamplerresolver.h"

MuseSoundChooser::MuseSoundChooser(MuseSamplerLibHandlerPtr lib) : articulationSelector(ArrowListSelector("Selected Articulations" , "Available Articulations", ARTICULATION_NAMES))
{
    this->libPointer = lib;
    
    instrumentsByCategory = MuseSamplerResolver::getGroupedInstruments(lib);
    
    //set up category chooser
    for(InstrumentCategory category : instrumentsByCategory.categories) {
        categoryChooser.addItem(category.name, category.instId);
    }
    
    categoryChooser.onChange = [this] {
        updateInstrumentChooser();
    };
    
    instrumentChooser.onChange = [this] {
        const MuseSamplerInstrument selectedInstrument = getSelectedInstrument();
        for(InstrumentChangeListener *listener : listeners.getListeners()) {
            listener->onInstrumentChanged(selectedInstrument);
        }
    };
    
    articulationSelector.onChange = [this] {
        const std::vector<Articulation> arts = getSelectedArticulations();
        for(InstrumentChangeListener *listener : listeners.getListeners()) {
            listener->onArticulationsChanged(arts);
        }
    };
    
    categoryChooser.setSelectedItemIndex(0);

    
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
    addAndMakeVisible(categoryChooser);
    addAndMakeVisible(articulationSelector);
}

void MuseSoundChooser::addListener(InstrumentChangeListener *listener) {
    listeners.add(listener);
}

void MuseSoundChooser::removeListener(InstrumentChangeListener *listener) {
    listeners.remove(listener);
}

const MuseSamplerInstrument MuseSoundChooser::getSelectedInstrument() {
    int selectedId = categoryChooser.getSelectedId();
    InstrumentList list = instrumentsByCategory.categoryToInstruments.at(selectedId);
    int instIdx = instrumentChooser.getSelectedItemIndex();
    return list[instIdx];
}

const std::vector<Articulation> MuseSoundChooser::getSelectedArticulations() {
    std::vector<Articulation> result;
    for(int idx : articulationSelector.getSelectedIndexes()) {
        result.push_back(ARTICULATION_TYPES[idx]);
    }
    return result;
}

void MuseSoundChooser::resized() 
{
    int border = 0;
    int chooserIndent = 200;
    int buttonStartHeight = 0;
    //vertical space between the combo box rows
    int betweenVerticalSpace = 10;
    int rowHeight = 24;
    
    const int numItems = 2;
    juce::Label* labels[numItems] = {&categoryLabel, &instrumentChooserLabel};
    juce::ComboBox* comboBoxes[numItems] = {&categoryChooser, &instrumentChooser};

    
    int currentY = buttonStartHeight;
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

void MuseSoundChooser::updateInstrumentChooser() {
    int selectedId = categoryChooser.getSelectedId();
    InstrumentList list = instrumentsByCategory.categoryToInstruments.at(selectedId);
    instrumentChooser.clear(juce::dontSendNotification);
    for(MuseSamplerInstrument inst : list) {
        instrumentChooser.addItem(inst.internalName, inst.instrumentUniqueId);
    }
    instrumentChooser.setSelectedItemIndex(0);
}
