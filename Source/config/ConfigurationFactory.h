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
#ifndef ConfigurationFactory_h
#define ConfigurationFactory_h

#include "MacOsConfiguration.h"
#include "WindowsConfiguration.h"
#include "LinuxConfiguration.h"

#include <JuceHeader.h>

//Factory class that serves up the Configuration
//corresponding to the user's OS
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
