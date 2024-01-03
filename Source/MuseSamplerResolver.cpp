/*
 * SPDX-License-Identifier: GPL-3.0-only
 * MuseScore-CLA-applies
 *
 * MuseScore
 * Music Composition & Notation
 *
 * Copyright (C) 2022 MuseScore BVBA and others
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
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#include "musesamplerresolver.h"

#include <stdio.h>

/**
 * Locates and initializes the MuseSounds library
 */
void MuseSamplerResolver::init()
{
    Configuration* config = ConfigurationFactory::getCurrentConfiguration();
    juce::File path = config->getUserLibraryPath();
    if (path.exists()) {
        m_libHandler = std::make_shared<MuseSamplerLibHandler>(path);
        if (checkLibrary()) {
            return;
        }
    }

    // Use fallback
    path = config->getFallbackPath();
    m_libHandler = std::make_shared<MuseSamplerLibHandler>(path);
    if (!checkLibrary()) {
        m_libHandler.reset();
    }
}

/**
 * Gets a pointer to the MuseSounds library
 */
MuseSamplerLibHandlerPtr MuseSamplerResolver::getMuseSoundsLibPointer() const
{
    if (!m_libHandler) {
        return nullptr;
    }
    return m_libHandler;
}

/**
 * Gets the avaiilable instruments, grouped by MuseSounds package
 */
/* static */ InstrumentGroupings MuseSamplerResolver::getGroupedInstruments(MuseSamplerLibHandlerPtr handler)  {
    InstrumentGroupings result;

    //Use a temporary hashmap to keep track of what muse sounds
    //packages we have seen so far and what indices have been assigned
    //to them
    HashMap<String, int> instrumentPackageNameToIndex;
    
    //read the entire list of instruments
    InstrumentList list = readInstrumentList(handler);
    
    //the next package index to assign
    int nextInstrumentPackageId = 1; //start with 1 since combo box requires id > 0
    
    //Add each instrument to the list for its MuseSounds package
    for(MuseSamplerInstrument inst : list) {
        //First, determine the index of the category in the list.
        int instrumentPackageIndex;
        
        //Check if an id has been assigned to the index
        if(! instrumentPackageNameToIndex.contains(inst.instrumentPackageName)) {
            //An id has not been assigned to the index.  Assign one and
            //update instrumentPackageNameToIndex
            instrumentPackageIndex = nextInstrumentPackageId++;
            std::cout << "Found package: " << inst.instrumentPackageName << "Assigned Id: " << instrumentPackageIndex << "\n";
 
            instrumentPackageNameToIndex.set(inst.instrumentPackageName, instrumentPackageIndex);
        }
        else {
            //An id has been assigned.  Use the assigned id
            instrumentPackageIndex = instrumentPackageNameToIndex[inst.instrumentPackageName];
        }
        
        //Check if there is an existing instrument list for the MuseSounds package.  If
        //not, create one
        if (result.packageToInstruments.find(instrumentPackageIndex) == result.packageToInstruments.cend()) {
            result.packageToInstruments[instrumentPackageIndex] = InstrumentList();
        }

        //Add this instrument to the list
        result.packageToInstruments[instrumentPackageIndex].push_back(std::move(inst));
    }
    
    //Sort the MuseSound packages by name and set result.packages
    //to the sorted list.  They are sorted because the order here
    //determines the order in which they show up in the Muse Sound
    //Chooser combo box
    HashMap<String, int>::Iterator it (instrumentPackageNameToIndex);
     
    //extract and sort packages by name (using overloaded < operator)
    std::vector<MuseSoundsPackage> packages;
    while (it.next())
    {
        MuseSoundsPackage cat = MuseSoundsPackage(it.getValue(), it.getKey());
        packages.push_back(cat);
    }
    std::sort(packages.begin(), packages.end());

    //add sorted categories to result in correct order.  result.categories
    //cannot be sorted because of the const categories
    for(MuseSoundsPackage cat : packages) {
        result.packages.push_back(std::move(cat));

    }
    return result;
}

/**
 *  Reads the list of available instruments from the MuseSounds library
 */
/* static */ InstrumentList MuseSamplerResolver::readInstrumentList(MuseSamplerLibHandlerPtr handler)
{
    InstrumentList result;

    if (!handler) {
        return result;
    }

    auto instrumentList = handler->getInstrumentList();
    while (auto instrument = handler->getNextInstrument(instrumentList))
    {
        MuseSamplerInstrument toAdd;
        int instrumentId = handler->getInstrumentId(instrument);
        toAdd.instrumentId = instrumentId;
        
        String instrumentName = String::fromUTF8(handler->getInstrumentName(instrument));
        toAdd.instrumentName = instrumentName;
        
        String instrumentPackageName = String::fromUTF8(handler->getInstrumentCategory(instrument));
        toAdd.instrumentPackageName = instrumentPackageName;

        std::cout << "instrumentId: " << instrumentId << "\n";
        std::cout << "instrumentName: " << instrumentName << "\n";
        std::cout << "instrumentPackageName: " << instrumentPackageName << "\n";
        std::cout << "\n";
        result.push_back(std::move(toAdd));
    }

    return result;
}

/**
 * Gets the version of the MuseSounds library
 */
String MuseSamplerResolver::version() const
{
    if (!m_libHandler) {
        return std::string();
    }

    return String::fromUTF8(m_libHandler->getVersionString()).toStdString();
}

/**
 * Checks whether MuseSounds was found
 */
bool MuseSamplerResolver::isInstalled() const
{
    if (m_libHandler) {
        return true;
    }

    return false;
}

/**
 * Checks whether the MuseSounds library is valid
 */
bool MuseSamplerResolver::checkLibrary() const
{
    if (!m_libHandler->isValid()) {
        std::cerr << "Incompatible MuseSampler library; ignoring";
        return false;
    }

    return true;
}
