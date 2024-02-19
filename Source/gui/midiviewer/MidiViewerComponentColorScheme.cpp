//
//  MidiViewerComponentColorScheme.cpp
//  MuseSoundsExplorer
//
//  Created by Jeff Hagelberg on 2/18/24.
//

#include "MidiViewerComponentColorScheme.h"

/* static */ const ColorScheme ColorSchemes::DARK_SCHEME = ColorSchemes::getDarkColorScheme();
/* static */ const ColorScheme ColorSchemes::LIGHT_SCHEME = ColorSchemes::getLightColorScheme();

/* static */ const ColorScheme ColorSchemes::getDarkColorScheme() {
    //for now
    return getLightColorScheme();
}


/* static  */ const ColorScheme & ColorSchemes::getCurrentColorScheme() {
    if (Desktop::getInstance().isDarkModeActive()) {
        return DARK_SCHEME;
    }
    return LIGHT_SCHEME;
}

/* static */ const ColorScheme ColorSchemes::getLightColorScheme() {
    ColorScheme scheme;
    scheme.wholeBeatLineColur =  Colour(217, 217, 217); //light gray
    //scheme.rulerBackgroundColor = Colour(125, 188, 197);
    scheme.rulerBackgroundColor = Colour(188, 198, 198);
    scheme.measureLineColour = Colours::black;
    scheme.measureNumberColor = Colours::black;
    scheme.measureRowBackgroundColor = Colour(243, 243, 243);
    scheme.measureRowAltBackgroundColour = Colour(250, 250, 250);
    //scheme.pitchSeparatorLineColor = Colour(217, 217, 217);
    scheme.pitchSeparatorLineColor = Colours::transparentWhite;
    scheme.rulerBottomLineColor = Colours::black;

    return scheme;
}


