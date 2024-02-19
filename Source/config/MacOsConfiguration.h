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

#ifndef MacOsConfiguration_h
#define MacOsConfiguration_h

#include "Configuration.h"

//MacOX-specific configuration class
class MacOsConfiguration : public Configuration {
public:

    /**
     * Singletons should not be cloneable.
     */
    MacOsConfiguration(MacOsConfiguration &other) = delete;
    
    /**
     * Singletons should not be assignable.
     */
    void operator=(const MacOsConfiguration &) = delete;
    
    const File getFallbackPath() const override;
    
    static MacOsConfiguration* getInstance();
private:
    
    //Singleton constructor
    MacOsConfiguration() {
        
    }
    
    ~MacOsConfiguration() override {
        
    }
    
    const std::vector<String> getDefaultPaths() const override;
    
    const inline juce::String getLibraryName() const;
    
    static MacOsConfiguration* m_instance;
};
#endif /* MacOsConfiguration_h */
