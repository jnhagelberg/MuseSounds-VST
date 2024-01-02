//
//  MacOsConfiguration.cpp
//  AudioSynthesiserDemo - App
//
//  Created by Jeff Hagelberg on 1/2/24.
//  Copyright © 2024 JUCE. All rights reserved.
//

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
