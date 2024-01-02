//
//  Configuration.h
//  AudioSynthesiserDemo
//
//  Created by Jeff Hagelberg on 1/2/24.
//  Copyright © 2024 JUCE. All rights reserved.
//

#ifndef Configuration_h
#define Configuration_h

#include <JuceHeader.h>

class Configuration {
public:
    
    ~Configuration() {
         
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
