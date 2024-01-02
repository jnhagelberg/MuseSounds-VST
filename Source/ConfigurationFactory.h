//
//  ConfigurationFactory.h
//  AudioSynthesiserDemo
//
//  Created by Jeff Hagelberg on 1/2/24.
//  Copyright © 2024 JUCE. All rights reserved.
//

#ifndef ConfigurationFactory_h
#define ConfigurationFactory_h

#include "MacOsConfiguration.h"
#include "WindowsConfiguration.h"
#include "LinuxConfiguration.h"

#include <JuceHeader.h>

class ConfigurationFactory {
public:
    static Configuration* getCurrentConfiguration() {
        SystemStats::OperatingSystemType osType = SystemStats::getOperatingSystemType();
        if ((osType & SystemStats::OperatingSystemType::MacOSX) != 0) {
            return MacOsConfiguration::getInstance();
        }
        if ((osType & SystemStats::OperatingSystemType::Windows) != 0) {
            return WindowsConfiguration::getInstance();
        }
        return LinuxConfiguration::getInstance();
    }

};

#endif /* ConfigurationFactory_h */
