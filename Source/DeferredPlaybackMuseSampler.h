//
//  DeferredPlaybackMuseSampler.hpp
//  MuseSoundsExplorer
//
//  Created by Jeff Hagelberg on 1/4/24.
//  Copyright © 2024 JUCE. All rights reserved.
//

#ifndef DeferredPlaybackMuseSampler_h
#define DeferredPlaybackMuseSampler_h

#include "MuseSoundsEventGenerator.h"
#include <stdio.h>
#include "libhandler.h"
#include "AbstractMuseSampler.h"
#include "ISamplerLib.h"

class DeferredPlaybackMuseSampler : public AbstractMuseSampler {
public:
    DeferredPlaybackMuseSampler(MuseSamplerLibHandlerPtr rawLib, std::shared_ptr<ISamplerLib> samplerLib);
    ~DeferredPlaybackMuseSampler();
protected:
    void handleMidiNoteOnNoteOff(const juce::MidiMessage& message);
private:
   // MuseSoundsEventGenerator m_eventGenerator;
};
#endif /* DeferredPlaybackMuseSampler_hpp */
