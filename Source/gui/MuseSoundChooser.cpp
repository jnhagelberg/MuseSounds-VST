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
#include "../sampler/MuseSamplerResolver.h"
#include "../sampler/ISamplerLib.h"

/* static */ StringArray MuseSoundChooser::determineArticulationNames()  {
    StringArray result;
    for(Articulation art : ARTICULATION_TYPES) {
        result.add(art.displayName);
    }
    return result;
}
/* static */ const StringArray MuseSoundChooser::ARTICULATION_NAMES = determineArticulationNames();

/* static */ std::shared_ptr<MuseSoundChooser::ArticulationHashMap> MuseSoundChooser::buildArticulationsMap()  {
std::shared_ptr<MuseSoundChooser::ArticulationHashMap> result = std::make_shared<MuseSoundChooser::ArticulationHashMap>();
    unsigned int i = 0;
    for(const Articulation& articulation : ARTICULATION_TYPES) {
        result->set(articulation, i++);
    }
    return result;
}

/* static */ const std::shared_ptr<const MuseSoundChooser::ArticulationHashMap> MuseSoundChooser::ARTICULATION_TO_INDEX = buildArticulationsMap();

/**
 * Constructor
 */
MuseSoundChooser::MuseSoundChooser(std::optional<const MuseSamplerInstrument> selectedInst, const std::vector<const Articulation> selectedArticulations, std::shared_ptr<ISamplerLib> lib) : m_articulationSelector(ArrowListSelector("Selected Articulations" , "Available Articulations", MuseSoundChooser::ARTICULATION_NAMES))
{
    this->m_libPointer = lib;
    
    readInstrumentInformation();
    
    //set up category chooser
    for(MuseSoundsPackage category : m_packages) {
        m_museSoundsPackageChooser.addItem(category.name, category.instId);
    }
    
    //set up package chooser -- when a package is chosen, update the
    //instrument list to show the instruments in the package
    m_museSoundsPackageChooser.onChange = [this] {
        updateInstrumentChooser();
        m_instrumentChooser.setSelectedItemIndex(0);
    };
    
    //set up instrument chooser -- call listeners when the selected instrument changes
    m_instrumentChooser.onChange = [this] {
        const MuseSamplerInstrument selectedInstrument = getSelectedInstrument();
        for(InstrumentChangeListener *listener : m_listenerList.getListeners()) {
            listener->onInstrumentChanged(selectedInstrument);
        }
    };
    
    //set up articulation slector - call listeners when the selected articulations change
    m_articulationSelector.onChange = [this] {
        const std::unordered_set<Articulation> arts = getSelectedArticulations();
        for(InstrumentChangeListener *listener : m_listenerList.getListeners()) {
            listener->onArticulationsChanged(arts);
        }
    };
    
    //set up muse sounds package chooser
    if(selectedInst.has_value()) {
        setSelectedInstrument(selectedInst.value());
    }
    else {
        m_museSoundsPackageChooser.setSelectedItemIndex(0);
    }
    for(const Articulation& art : selectedArticulations) {
        setArticulationSelected(art, true);
    }
    
    //set up category label
    
    m_categoryLabel.setFont (juce::Font (16.0f, juce::Font::plain));
    m_categoryLabel.setText ("Muse Sounds Package", juce::dontSendNotification);
    m_categoryLabel.setJustificationType (juce::Justification::left);
  
    
    
    //set up instrument chooser label
    m_instrumentChooserLabel.setFont (juce::Font (16.0f, juce::Font::plain));
    m_instrumentChooserLabel.setText("Instrument",  juce::dontSendNotification);
    
    //set up instrument chooser
    if(selectedInst.has_value()) {
        setSelectedInstrument(*selectedInst);
    }
    else {
        updateInstrumentChooser();
        m_instrumentChooser.setSelectedItemIndex(0);
    }
    
    addAndMakeVisible(m_categoryLabel);
    addAndMakeVisible(m_instrumentChooserLabel);
    addAndMakeVisible(m_instrumentChooser);
    addAndMakeVisible(m_museSoundsPackageChooser);
    addAndMakeVisible(m_articulationSelector);
}

void MuseSoundChooser::readInstrumentInformation() {
        
    //read the entire list of instruments
    InstrumentList list = m_libPointer->readInstrumentList();
    
    //the next package index to assign
    int nextInstrumentPackageId = 1; //start with 1 since combo box requires id > 0
    
    //Add each instrument to the list for its MuseSounds package
    for(MuseSamplerInstrument inst : list) {
        //First, determine the index of the category in the list.
        int instrumentPackageIndex;
        
        //Check if an id has been assigned to the index
        if(! m_instrumentPackageNameToIndex.contains(inst.instrumentPackageName)) {
            //An id has not been assigned to the index.  Assign one and
            //update instrumentPackageNameToIndex
            instrumentPackageIndex = nextInstrumentPackageId++;
            std::cout << "Found package: " << inst.instrumentPackageName << "Assigned Id: " << instrumentPackageIndex << "\n";
 
            m_instrumentPackageNameToIndex.set(inst.instrumentPackageName, instrumentPackageIndex);
        }
        else {
            //An id has been assigned.  Use the assigned id
            instrumentPackageIndex = m_instrumentPackageNameToIndex[inst.instrumentPackageName];
        }
        
        //Check if there is an existing instrument list for the MuseSounds package.  If
        //not, create one
        if (this->m_packageToInstruments.find(instrumentPackageIndex) == this->m_packageToInstruments.cend()) {
            this->m_packageToInstruments[instrumentPackageIndex] = InstrumentList();
        }

        //Add this instrument to the list
        this->m_packageToInstruments[instrumentPackageIndex].push_back(std::move(inst));
    }
    
    //Sort the MuseSound packages by name and set result.packages
    //to the sorted list.  They are sorted because the order here
    //determines the order in which they show up in the Muse Sound
    //Chooser combo box
    HashMap<String, int>::Iterator it (m_instrumentPackageNameToIndex);
     
    //extract and sort packages by name (using overloaded < operator)
    std::vector<MuseSoundsPackage> tempPackages;
    while (it.next())
    {
        MuseSoundsPackage cat = MuseSoundsPackage(it.getValue(), it.getKey());
        tempPackages.push_back(cat);
    }
    std::sort(tempPackages.begin(), tempPackages.end());

    //add sorted categories to result in correct order.  result.categories
    //cannot be sorted because of the const categories
    for(MuseSoundsPackage cat : tempPackages) {
        this->m_packages.push_back(std::move(cat));

    }
}

/**
 * Adds an InstrumentChangedListener
 */
void MuseSoundChooser::addListener(InstrumentChangeListener *listener) {
    m_listenerList.add(listener);
}

/**
 * Removes an InstrumentChangedListener
 */
void MuseSoundChooser::removeListener(InstrumentChangeListener *listener) {
    m_listenerList.remove(listener);
}

void MuseSoundChooser::setSelectedInstrument(MuseSamplerInstrument inst) {
    int instrumentId = inst.instrumentId;
    int categoryId = m_instrumentPackageNameToIndex[inst.instrumentPackageName];
    m_museSoundsPackageChooser.setSelectedId(categoryId, NotificationType::dontSendNotification);
    updateInstrumentChooser();
    m_instrumentChooser.setSelectedId(instrumentId, NotificationType::dontSendNotification);
}

void MuseSoundChooser::setArticulationSelected(Articulation art, bool selected) {
    unsigned int idx = (*ARTICULATION_TO_INDEX)[art];
    m_articulationSelector.setSelected(idx, selected);
}

bool MuseSoundChooser::isArticulationSelected(Articulation art) const {
    const std::unordered_set<Articulation> arts = getSelectedArticulations();
    for(Articulation selectedArt : arts) {
        if (selectedArt == art) {
            return true;
        }
    }
    return false;
}

/**
 * Gets the currenty selected instrument
 */
const MuseSamplerInstrument MuseSoundChooser::getSelectedInstrument() const {
    int selectedId = m_museSoundsPackageChooser.getSelectedId();
    InstrumentList list = m_packageToInstruments.at(selectedId);
    unsigned int instIdx = (unsigned int)m_instrumentChooser.getSelectedItemIndex();
    return list[instIdx];
}

/**
 * Gets the current set of selected articulations
 */
const std::unordered_set<Articulation> MuseSoundChooser::getSelectedArticulations() const {
    std::unordered_set<Articulation> result;
    for(unsigned int idx : m_articulationSelector.getSelectedIndexes()) {
        result.insert(ARTICULATION_TYPES[idx]);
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
    juce::Label* labels[numItems] = {&m_categoryLabel, &m_instrumentChooserLabel};
    juce::ComboBox* comboBoxes[numItems] = {&m_museSoundsPackageChooser, &m_instrumentChooser};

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
    m_articulationSelector.setBounds(border, currentY, getWidth() - 20, getHeight() - currentY - border);
}

/**
 * Updates the instrument chooser when the selected MuseSounds package changes
 * to show the list of instruments in the newly selected MuseSounds package
 */
void MuseSoundChooser::updateInstrumentChooser() {
    int selectedId = m_museSoundsPackageChooser.getSelectedId();
    InstrumentList list = m_packageToInstruments.at(selectedId);
    m_instrumentChooser.clear(juce::dontSendNotification);
    for(MuseSamplerInstrument inst : list) {
        m_instrumentChooser.addItem(inst.instrumentName, inst.instrumentId);
    }

}
