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
#ifndef MuseSamplerInstrument_h
#define MuseSamplerInstrument_h

#include <JuceHeader.h>

/**
 * A Muse Sampler Instrument
 */
struct MuseSamplerInstrument {
    String instrumentName;
    String instrumentPackageName;
    int instrumentId;
};
using InstrumentList = std::vector<const MuseSamplerInstrument>;

/**
 * MuseSounds package (eg "Muse Strings")
 */
struct MuseSoundsPackage {
    MuseSoundsPackage(int theInstId, const juce::String& theName) {
        this->instId = theInstId;
        this->name = theName;
    }
    
    MuseSoundsPackage(const MuseSoundsPackage& toCopy) :
        MuseSoundsPackage(toCopy.instId, toCopy.name) {
    }
    
    MuseSoundsPackage& operator=(MuseSoundsPackage const& item) {
        this->name = item.name;
        this->instId = item.instId;
        return *this;
    }
    
    int instId;
    juce::String name;
    
    //Overloads < for use in sorting
    bool operator<(const MuseSoundsPackage& other) const noexcept  {
        return name <  other.name;
    }
};

/**
 * Available MuseSounds packages and the instruments
 * in each package
 */
struct InstrumentGroupings {
    
    std::vector<const MuseSoundsPackage> packages;
    std::unordered_map<int, InstrumentList> packageToInstruments;
};

#endif /* MuseSamplerInstrument_h */
