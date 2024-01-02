//
//  MacOsConfiguration.h
//  AudioSynthesiserDemo
//
//  Created by Jeff Hagelberg on 1/2/24.
//  Copyright © 2024 JUCE. All rights reserved.
//

#ifndef MacOsConfiguration_h
#define MacOsConfiguration_h

#include "Configuration.h"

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
    
    ~MacOsConfiguration() {
        
    }
    
    const std::vector<String> getDefaultPaths() const override;
    
    const inline juce::String getLibraryName() const;
    
    static MacOsConfiguration* m_instance;
};
#endif /* MacOsConfiguration_h */
