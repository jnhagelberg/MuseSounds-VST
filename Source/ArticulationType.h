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

#ifndef ArticulationType_h
#define ArticulationType_h

#include "apitypes.h"
#include <JuceHeader.h>

struct Articulation {
    Articulation(String theName, ms_NoteArticulation art) {
        this->name = theName;
        this->articulation = art;
    }
    bool operator==(const Articulation& other) const noexcept {
        return articulation == other.articulation;
    }
    
    bool operator==(Articulation& other) const noexcept {
        return articulation == other.articulation;
    }
    juce::String name;
    ms_NoteArticulation articulation;
    
    
};

struct ArticulationHashGeneration {
    int generateHash (Articulation key, int upperLimit) const noexcept {
        // The function must return a value 0 <= x < upperLimit
        uint64_t value = static_cast<uint64_t>(key.articulation);
        return value % upperLimit;
    }
    
//    int generateHash (const Articulation key, int upperLimit) const noexcept {
//        // The function must return a value 0 <= x < upperLimit
//        uint64_t value = static_cast<uint64_t>(key.articulation);
//        return value % upperLimit;
//    }
};
    
/**
 * List of atriculations.  Contains the name to show in the UI along
 * with the corresponding ms_NoteArticulation constant.
 */
static const std::vector<const Articulation> ARTICULATION_TYPES = {
    Articulation("Staccato", ms_NoteArticulation_Staccato),
    Articulation("Staccatissimo", ms_NoteArticulation_Staccatissimo),
    Articulation("Accent", ms_NoteArticulation_Accent),
    Articulation("Tenuto", ms_NoteArticulation_Tenuto),
    Articulation("Marcato", ms_NoteArticulation_Marcato),
    Articulation("Harmonics", ms_NoteArticulation_Harmonics),
    Articulation("Mute", ms_NoteArticulation_Mute),
    Articulation("Slur", ms_NoteArticulation_Slur),
    Articulation("Trill", ms_NoteArticulation_Trill),
    
    Articulation("Arpeggio Up", ms_NoteArticulation_ArpeggioUp),
    Articulation("Arpeggio Down", ms_NoteArticulation_ArpeggioDown),
    Articulation("Tremola 8th", ms_NoteArticulation_Tremolo1),
    Articulation("Tremola 16th", ms_NoteArticulation_Tremolo2),
    Articulation("Tremola 32nd", ms_NoteArticulation_Tremolo3),
    Articulation("Discrete Glissando", ms_NoteArticulation_Glissando),
    Articulation("Continuous Glissando (Slide)", ms_NoteArticulation_Portamento),
    
    Articulation("Scoop", ms_NoteArticulation_Scoop),
    Articulation("Plop", ms_NoteArticulation_Plop),
    Articulation("Doit", ms_NoteArticulation_Doit),
    Articulation("Fall", ms_NoteArticulation_Fall),
    Articulation("Appoggiatura", ms_NoteArticulation_Appoggiatura),
    Articulation("Acciaccatura", ms_NoteArticulation_Acciaccatura),
    
    Articulation("Cross Note", ms_NoteArticulation_XNote),
    Articulation("Ghost Note", ms_NoteArticulation_Ghost),
    Articulation("Circle Note", ms_NoteArticulation_Circle),
    Articulation("Triangle Note", ms_NoteArticulation_Triangle),
    Articulation("Diamond Note", ms_NoteArticulation_Diamond),

    Articulation{"Pizzicato", ms_NoteArticulation_Pizzicato },
    Articulation{"Snap Pizzicato", ms_NoteArticulation_SnapPizzicato },
    
    Articulation("Upper Mordent", ms_NoteArticulation_MordentWhole),
    Articulation("Lower Mordent", ms_NoteArticulation_MordentInvertedWhole),
    Articulation("Turn", ms_NoteArticulation_TurnWholeWhole),
    Articulation("Inverted Turn", ms_NoteArticulation_TurnInvertedWholeWhole),
    
    Articulation("Col Legno", ms_NoteArticulation_ColLegno),
    Articulation("Sul Tasto", ms_NoteArticulation_SulTasto),
    Articulation("Sul Ponticello", ms_NoteArticulation_SulPonticello)
};

/**
 Note: muse sounds supports the folliwing additional articulation types.  I have omitted them because
 they are not used in MuseScore:
 
 ms_NoteArticulation_MordentSemi = 1LL << 8,
 ms_NoteArticulation_MordentInvertedSemi = 1LL << 10,
 ms_NoteArticulation_TurnSemiWhole = 1LL << 12,
 ms_NoteArticulation_TurnSemiSemi = 1LL << 13,
 ms_NoteArticulation_TurnWholeSemi = 1LL << 15,
 ms_NoteArticulation_TurnInvertedSemiWhole = 1LL << 16,
 ms_NoteArticulation_TurnInvertedSemiSemi = 1LL << 17,
 ms_NoteArticulation_TurnInvertedWholeSemi = 1LL << 19,
 */

#endif /* ArticulationType_h */
