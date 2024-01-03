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

#include "MacOsConfiguration.h"


MacOsConfiguration * MacOsConfiguration::m_instance = nullptr;

/* static */ MacOsConfiguration* MacOsConfiguration::getInstance() {
    if(m_instance == nullptr){
        m_instance = new MacOsConfiguration();
    }
    return m_instance;
}

const std::vector<String> MacOsConfiguration::getDefaultPaths() const {
    std::vector<String> result;
    const String relativePath = "/Library/Application Support/MuseSampler/lib/" + getLibraryName();
    String path = String(std::getenv("HOME")) + "/Library/Application Support/MuseSampler/lib/" + getLibraryName();
    result.push_back(path);
    result.push_back(relativePath);
    return result;
}

const File MacOsConfiguration::getFallbackPath() const  {
    return File("/usr/local/lib/" + getLibraryName());
}

const inline juce::String MacOsConfiguration::getLibraryName() const {
    return "libMuseSamplerCoreLib.dylib";
}
