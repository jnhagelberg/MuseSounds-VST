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

#ifndef WindowsConfiguration_h
#define WindowsConfiguration_h

#include <JuceHeader.h>
#include "Configuration.h"

//Windows-specific configuration class
class WindowsConfiguration : public Configuration {
public:
    /**
     * Singletons should not be cloneable.
     */
    WindowsConfiguration(WindowsConfiguration &other) = delete;
    
    /**
     * Singletons should not be assignable.
     */
    void operator=(const WindowsConfiguration &) = delete;
    
    static WindowsConfiguration* getInstance();

    const File getFallbackPath() const override;
    
private:
    
    //Singleton constructor
    WindowsConfiguration() {
        
    }
    
    ~WindowsConfiguration() override {
        
    }
    
    const inline String getLibraryName() const;
    const std::vector<String> getDefaultPaths() const override;
    
    static WindowsConfiguration* m_instance;
};

#endif /* WindowsConfiguration_h */
