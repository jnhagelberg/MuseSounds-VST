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

struct MuseSamplerInstrument {
    String internalName;
    String internalCategory;
    String instrumentPack;
    String instrumentSoundId;
    int instrumentUniqueId;
};
using InstrumentList = std::vector<const MuseSamplerInstrument>;

struct InstrumentCategory {
    InstrumentCategory(int instId, const juce::String& name) {
        this->instId = instId;
        this->name = name;
    }
    
    InstrumentCategory& operator=(InstrumentCategory const& item) {
        this->name = item.name;
        this->instId = item.instId;
        return *this;
    }
    
    int instId;
    juce::String name;
    
    //Overloads < for use in sorting
    bool operator<(const InstrumentCategory& other) const noexcept  {
        return name <  other.name;
    }
};

struct InstrumentsByCategory {
    
    std::vector<const InstrumentCategory> categories;
    std::unordered_map<int, InstrumentList> categoryToInstruments;
};

#endif /* MuseSamplerInstrument_h */
