//
//  PlaybackInfo.hpp
//  UnitTestRunner
//
//  Created by Jeff Hagelberg on 2/4/24.
//

#ifndef PlaybackInfo_h
#define PlaybackInfo_h

#include <stdio.h>
#include <iostream>
#include <JuceHeader.h>

struct PlaybackInfo {
    PlaybackInfo();
    PlaybackInfo(float tempo, int beatsPerMeasure, int subdivisionQuantifier);
    float tempo;
    int beatsPerMeasure; //time signature numberator
    int subdivisionQuantifier; //time signature denominator
    bool operator==(const PlaybackInfo& other) const;
    double getMeasuresPerSecond() const;
};

juce::String&  operator<< (juce::String& string1, PlaybackInfo &value);

#endif /* PlaybackInfo_hpp */
