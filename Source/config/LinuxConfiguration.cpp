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

#include "LinuxConfiguration.h"

LinuxConfiguration* LinuxConfiguration::m_instance = nullptr;

/* static */ LinuxConfiguration* LinuxConfiguration::getInstance() {
    if(m_instance == nullptr){
        m_instance = new LinuxConfiguration();
    }
    return m_instance;
}

const std::vector<String>LinuxConfiguration::getDefaultPaths() const {
    std::vector<String> result;
    result.push_back(String(std::getenv("HOME")) + "/.local/share/" + getLibraryName());
    result.push_back("/usr/local/share/" + getLibraryName());
    result.push_back("/usr/share/" + getLibraryName());
    return result;
}

const File LinuxConfiguration::getFallbackPath() const {
    return  File(getLibraryName());
}

const inline juce::String LinuxConfiguration::getLibraryName() const {
    return "libMuseSamplerCoreLib.so";
}
