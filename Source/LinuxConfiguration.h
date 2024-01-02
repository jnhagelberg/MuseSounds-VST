//
//  LinuxConfiguration.h
//  AudioSynthesiserDemo
//
//  Created by Jeff Hagelberg on 1/2/24.
//  Copyright © 2024 JUCE. All rights reserved.
//

#ifndef LinuxConfiguration_h
#define LinuxConfiguration_h

#include "Configuration.h"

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
    
    ~LinuxConfiguration() {
        
    }
    
    static LinuxConfiguration* m_instance;
};

#endif /* LinuxConfiguration_h */
