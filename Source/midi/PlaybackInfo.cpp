//
//  PlaybackInfo.cpp
//  UnitTestRunner
//
//  Created by Jeff Hagelberg on 2/4/24.
//

#include "PlaybackInfo.h"
#include "../utils/Utilities.h"

PlaybackInfo::PlaybackInfo() {
    
}

PlaybackInfo::PlaybackInfo(float tempo, int beatsPerMeasure, int subdivisionQuantifier) :
    tempo(tempo),
    beatsPerMeasure(beatsPerMeasure),
    subdivisionQuantifier(subdivisionQuantifier) {
    
}
bool PlaybackInfo::operator==(const PlaybackInfo& other) const {
    return beatsPerMeasure == other.beatsPerMeasure &&
            subdivisionQuantifier == other.subdivisionQuantifier &&
        mse::approx_equal(tempo, other.tempo);

}

double PlaybackInfo::getMeasuresPerSecond() const {
    return tempo / (beatsPerMeasure * 60.0);
}

juce::String&  operator<< (juce::String& s, PlaybackInfo &value) {
    
    return  s += ( "tempo:" + String(value.tempo) + ", beats per measure=" + String( value.beatsPerMeasure));
}

