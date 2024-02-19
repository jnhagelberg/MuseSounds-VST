//
//  MidiViewerComponentColorScheme.hpp
//  MuseSoundsExplorer
//
//  Created by Jeff Hagelberg on 2/18/24.
//

#ifndef MidiViewerComponentColorScheme_h
#define MidiViewerComponentColorScheme_h

#include <stdio.h>

#include <JuceHeader.h>

struct ColorScheme {

    Colour rulerBottomLineColor;
    Colour rulerBackgroundColor;
    Colour measureNumberColor;
    Colour wholeBeatLineColur;
    Colour measureLineColour;
    Colour measureRowBackgroundColor;
    Colour measureRowAltBackgroundColour;
    Colour noteRectangleBorderColor;
    Colour pitchSeparatorLineColor;
    
};

class ColorSchemes {
public:
    static const ColorScheme & getCurrentColorScheme();
    static const ColorScheme getDarkColorScheme();
    static const ColorScheme getLightColorScheme();
private:
    static const ColorScheme DARK_SCHEME;
    static const ColorScheme LIGHT_SCHEME;
};

#endif /* MidiViewerComponentColorScheme_hpp */
