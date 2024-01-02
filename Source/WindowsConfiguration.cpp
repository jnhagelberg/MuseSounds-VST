//
//  WindowsConfiguration.cpp
//  AudioSynthesiserDemo - App
//
//  Created by Jeff Hagelberg on 1/2/24.
//  Copyright © 2024 JUCE. All rights reserved.
//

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
