/*
 * SPDX-License-Identifier: GPL-3.0-only
 * MuseScore-CLA-applies
 *
 * MuseScore
 * Music Composition & Notation
 *
 * Copyright (C) 2022 MuseScore BVBA and others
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

//#include "types/version.h"
//#include "libsampler.h"
//#include "musesamplerwrapper.h"

//#include "log.h"

//using namespace mu;
//using namespace mu::async;
//using namespace mu::audio;
//using namespace mu::audio::synth;
//using namespace mu::musesampler;
//using namespace mu::framework;

#include <stdio.h>

void MuseSamplerResolver::init()
{

    juce::File path = config.userLibraryPath();
    if (path.exists()) {
        m_libHandler = std::make_shared<MuseSamplerLibHandler>(path);
        if (checkLibrary()) {
            return;
        }
    }

    // Use fallback
    path = config.fallbackLibraryPath();
    m_libHandler = std::make_shared<MuseSamplerLibHandler>(path);
    if (!checkLibrary()) {
        m_libHandler.reset();
    }
}

MuseSamplerLibHandlerPtr MuseSamplerResolver::resolveSynth() const
{
    if (!m_libHandler) {
        return nullptr;
    }
    return m_libHandler;
}


template<typename ... Bases>
struct overload : Bases ...
{
    using is_transparent = void;
    using Bases::operator() ... ;
};


struct char_pointer_hash
{
    auto operator()( const char* ptr ) const noexcept
    {
        return std::hash<std::string_view>{}( ptr );
    }
};

using transparent_string_hash = overload<
    std::hash<std::string>,
    std::hash<std::string_view>,
    char_pointer_hash
>;

using string_int_map = std::unordered_map<std::string,int,transparent_string_hash, std::equal_to<>>;

/* static */ InstrumentsByCategory MuseSamplerResolver::getGroupedInstruments(MuseSamplerLibHandlerPtr handler)  {
    InstrumentsByCategory result;

    string_int_map categoryNameToId;
    
    InstrumentList list = resolveResources(handler);
    int nextCategoryIdx = 1; //start with 1 since combo box requires id > 0
    for(MuseSamplerInstrument inst : list) {
        int categoryIndex;
        std::string category = inst.internalCategory.toStdString();
        if (categoryNameToId.find(category) == categoryNameToId.cend()) {
            //not found, add it
            categoryIndex = nextCategoryIdx++;
            std::cout << "Found category: " << category << "Assigned Id: " << categoryIndex << "\n";
 
            categoryNameToId[category] = categoryIndex;
        }
        else {
            categoryIndex = categoryNameToId.at(category);
        }
        

        if (result.categoryToInstruments.find(categoryIndex) == result.categoryToInstruments.cend()) {
            result.categoryToInstruments[categoryIndex] = InstrumentList();
        }

        result.categoryToInstruments[categoryIndex].push_back(std::move(inst));
    }

    for (const auto & [ key, value ] : categoryNameToId) {
        InstrumentCategory cat = InstrumentCategory(value, String(key));
        result.categories.push_back(std::move(cat));
    }

    return result;
}

/* static */ InstrumentList MuseSamplerResolver::resolveResources(MuseSamplerLibHandlerPtr handler)
{
    InstrumentList result;

    if (!handler) {
        return result;
    }

    auto instrumentList = handler->getInstrumentList();
    while (auto instrument = handler->getNextInstrument(instrumentList))
    {
        MuseSamplerInstrument toAdd;
        int uniqueId = handler->getInstrumentId(instrument);
        toAdd.instrumentUniqueId = uniqueId;
        
        String internalName = String::fromUTF8(handler->getInstrumentName(instrument));
        toAdd.internalName = internalName;
        
        String internalCategory = String::fromUTF8(handler->getInstrumentCategory(instrument));
        toAdd.internalCategory = internalCategory;
        
        String instrumentPack = String::fromUTF8(handler->getInstrumentPackage(instrument));
        toAdd.instrumentPack = instrumentPack;
        
        String instrumentSoundId = String::fromUTF8(handler->getMpeSoundId(instrument));
              
        if (instrumentSoundId.isEmpty()) {
            std::cerr << "MISSING INSTRUMENT ID for: " << internalName;
        }
    
        toAdd.instrumentSoundId = instrumentSoundId;

        std::cout << "uniqueId: " << uniqueId << "\n";
        std::cout << "internalName: " << internalName << "\n";
        std::cout << "internalCategory: " << internalCategory << "\n";
        std::cout << "instrumentPack: " << instrumentPack << "\n";
        std::cout << "instrumentSoundId: " << instrumentSoundId << "\n";
        std::cout << "\n";
        result.push_back(std::move(toAdd));
    }

    return result;
}


String MuseSamplerResolver::version() const
{
    if (!m_libHandler) {
        return std::string();
    }

    return String::fromUTF8(m_libHandler->getVersionString()).toStdString();
}

bool MuseSamplerResolver::isInstalled() const
{
    if (m_libHandler) {
        return true;
    }

    return false;
}

float MuseSamplerResolver::defaultReverbLevel(const String& instrumentSoundId) const
{
    if (!m_libHandler || !m_libHandler->getReverbLevel || instrumentSoundId.isEmpty()) {
        return 0.f;
    }

    auto instrumentList = m_libHandler->getInstrumentList();
    while (auto instrument = m_libHandler->getNextInstrument(instrumentList)) {
        String soundId = String::fromUTF8(m_libHandler->getMpeSoundId(instrument));

        if (instrumentSoundId == soundId) {
            return m_libHandler->getReverbLevel(instrument) / 100.f;
        }
    }

    return 0.f;
}

bool MuseSamplerResolver::checkLibrary() const
{
    if (!m_libHandler->isValid()) {
        std::cerr << "Incompatible MuseSampler library; ignoring";
        return false;
    }

    return true;
}

//String MuseSamplerResolver::buildMuseInstrumentId(const String& category, const String& name, int uniqueId) const
//{
//    StringList list;
//    list.append(category);
//    list.append(name);
//    list.append(String::fromStdString(std::to_string(uniqueId)));
//
//    return list.join(u"\\");
//}
