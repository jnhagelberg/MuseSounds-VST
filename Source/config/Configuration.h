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

#ifndef Configuration_h
#define Configuration_h

#include <JuceHeader.h>

//Configuration class to assist in locating the
//MuseSounds library
class Configuration {
public:
    
    virtual ~Configuration() {
         
    }
    
    // Preferred location
    const File getUserLibraryPath() const
    {
        // Override for testing/dev:
        if (const char* path = std::getenv("MUSESAMPLER_PATH")) {
            return File(path);
        }

        return this->getDefaultPath();
    }
    
    virtual const juce::File getFallbackPath() const = 0;
   
protected:
    
    const juce::File getDefaultPath() const {
        for(String s : getDefaultPaths()) {
            File f = File(s);
            if (f.existsAsFile()) {
                return  f;
            }
        }
        return File();
    }
    virtual const std::vector<juce::String> getDefaultPaths() const = 0;
   
};


#endif /* Configuration_h */
