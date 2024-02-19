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

#ifndef LinuxConfiguration_h
#define LinuxConfiguration_h

#include "Configuration.h"

//Linux-specific configuration class
class LinuxConfiguration : public Configuration {
public:
    
    /**
     * Singletons should not be cloneable.
     */
    LinuxConfiguration(LinuxConfiguration &other) = delete;

    /**
     * Singletons should not be assignable.
     */
    void operator=(const LinuxConfiguration &) = delete;
    
    static LinuxConfiguration* getInstance();
    
    const File getFallbackPath() const override;
private:
    
    const inline juce::String getLibraryName() const;
    
    const std::vector<String> getDefaultPaths() const override;
    
    //Singleton constructor
    LinuxConfiguration() {
        
    }
    
    ~LinuxConfiguration() override {
        
    }
    
    static LinuxConfiguration* m_instance;
};

#endif /* LinuxConfiguration_h */
