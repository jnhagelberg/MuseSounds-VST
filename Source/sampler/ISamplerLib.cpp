//
//  ISamplerLib.cpp
//  MuseSoundsExplorer
//
//  Created by Jeff Hagelberg on 1/11/24.
//

#include "ISamplerLib.h"
InstrumentGroupings ISamplerLib::getGroupedInstruments() {
    InstrumentGroupings result;

    //Use a temporary hashmap to keep track of what muse sounds
    //packages we have seen so far and what indices have been assigned
    //to them
    HashMap<String, int> instrumentPackageNameToIndex;
    
    //read the entire list of instruments
    InstrumentList list = readInstrumentList();
    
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
