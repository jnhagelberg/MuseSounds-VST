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

#include "WindowsConfiguration.h"

WindowsConfiguration * WindowsConfiguration::m_instance = nullptr;

/* static */ WindowsConfiguration* WindowsConfiguration::getInstance() {
    if(m_instance == nullptr){
        m_instance = new WindowsConfiguration();
    }
    return m_instance;
}


const inline String WindowsConfiguration::getLibraryName() const  {
    return "MuseSamplerCoreLib.dll";
}

const std::vector<String> WindowsConfiguration::getDefaultPaths() const {
    std::vector<String> result;
    const String RELATIVE_PATH  = "\\MuseSampler\\lib\\";
    
    result.push_back(String(std::getenv("HOME")) + "\\AppData\\Local" + RELATIVE_PATH + getLibraryName());
    
    //c:/ProgramData
    result.push_back(String(std::getenv("ALLUSERSPROFILE")) + RELATIVE_PATH + getLibraryName());
    
    return result;
}


const File WindowsConfiguration::getFallbackPath() const {
    return File(getLibraryName());
}
