//
//  LinuxConfiguration.c
//  AudioSynthesiserDemo - App
//
//  Created by Jeff Hagelberg on 1/2/24.
//  Copyright © 2024 JUCE. All rights reserved.
//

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
