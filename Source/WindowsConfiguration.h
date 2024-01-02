//
//  WindowsConfiguration.h
//  AudioSynthesiserDemo
//
//  Created by Jeff Hagelberg on 1/2/24.
//  Copyright © 2024 JUCE. All rights reserved.
//

#ifndef WindowsConfiguration_h
#define WindowsConfiguration_h

#include <JuceHeader.h>
#include "Configuration.h"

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
    
    ~WindowsConfiguration() {
        
    }
    
    const inline String getLibraryName() const;
    const std::vector<String> getDefaultPaths() const override;
    
    static WindowsConfiguration* m_instance;
};

#endif /* WindowsConfiguration_h */
