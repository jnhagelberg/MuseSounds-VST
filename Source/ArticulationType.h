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
    Articulation(String theName, String ident, ms_NoteArticulation art) {
        this->displayName = theName;
        this->articulation = art;
        this->identifier = ident;
    }
    bool operator==(const Articulation& other) const noexcept {
        return articulation == other.articulation;
    }
    
    bool operator==(Articulation& other) const noexcept {
        return articulation == other.articulation;
    }
    juce::String displayName;
    juce::String identifier;
    ms_NoteArticulation articulation;
};

//specialize hash for Articulation type
namespace std {
  template <> struct hash<Articulation>
  {
    size_t operator()(const Articulation & art) const {
        uint64_t value = static_cast<uint64_t>(art.articulation);
        return static_cast<size_t>(value);
    }
  };
}

/**
 * Allows Articulation to be used as a key in a HashMap
 */
struct ArticulationHashGeneration {
    int generateHash (Articulation key, int upperLimit) const noexcept {
        // The function must return a value 0 <= x < upperLimit
        uint64_t value = static_cast<uint64_t>(key.articulation);
        return DefaultHashFunctions::generateHash(value, upperLimit);
    }
};

/**
 * List of atriculations.  Contains the name to show in the UI along
 * with the corresponding ms_NoteArticulation constant.
 */
static const std::vector<const Articulation> ARTICULATION_TYPES = {
    Articulation("Staccato", "staccato", ms_NoteArticulation_Staccato),
    Articulation("Staccatissimo", "staccatissimo", ms_NoteArticulation_Staccatissimo),
    Articulation("Accent", "accent", ms_NoteArticulation_Accent),
    Articulation("Tenuto", "tenuto", ms_NoteArticulation_Tenuto),
    Articulation("Marcato", "marcato", ms_NoteArticulation_Marcato),
    Articulation("Harmonics", "harmonics", ms_NoteArticulation_Harmonics),
    Articulation("Mute", "mute", ms_NoteArticulation_Mute),
    Articulation("Slur", "slur", ms_NoteArticulation_Slur),
    Articulation("Trill", "trill", ms_NoteArticulation_Trill),
    
    Articulation("Arpeggio Up", "arpeggio_up", ms_NoteArticulation_ArpeggioUp),
    Articulation("Arpeggio Down", "arpeggio_down", ms_NoteArticulation_ArpeggioDown),
    Articulation("Tremola 8th", "tremola_8th", ms_NoteArticulation_Tremolo1),
    Articulation("Tremola 16th", "temola_16th", ms_NoteArticulation_Tremolo2),
    Articulation("Tremola 32nd", "termola_32nd", ms_NoteArticulation_Tremolo3),
    Articulation("Discrete Glissando", "discrete_gliss", ms_NoteArticulation_Glissando),
    Articulation("Continuous Glissando (Slide)","cont_gliss", ms_NoteArticulation_Portamento),
    
    Articulation("Scoop", "scoop", ms_NoteArticulation_Scoop),
    Articulation("Plop", "plop", ms_NoteArticulation_Plop),
    Articulation("Doit", "doit", ms_NoteArticulation_Doit),
    Articulation("Fall", "fall", ms_NoteArticulation_Fall),
    Articulation("Appoggiatura", "appoggiatura", ms_NoteArticulation_Appoggiatura),
    Articulation("Acciaccatura", "acciaccatura", ms_NoteArticulation_Acciaccatura),
    
    Articulation("Cross Note", "cross_note", ms_NoteArticulation_XNote),
    Articulation("Ghost Note", "ghost_note", ms_NoteArticulation_Ghost),
    Articulation("Circle Note", "circle_note", ms_NoteArticulation_Circle),
    Articulation("Triangle Note", "triangle_note", ms_NoteArticulation_Triangle),
    Articulation("Diamond Note", "diamond_note", ms_NoteArticulation_Diamond),

    Articulation{"Pizzicato", "pizzicato", ms_NoteArticulation_Pizzicato },
    Articulation{"Snap Pizzicato", "snap_pizzicato", ms_NoteArticulation_SnapPizzicato },
    
    Articulation("Upper Mordent", "upper_mordent", ms_NoteArticulation_MordentWhole),
    Articulation("Lower Mordent", "lower_mordent", ms_NoteArticulation_MordentInvertedWhole),
    Articulation("Turn", "turn", ms_NoteArticulation_TurnWholeWhole),
    Articulation("Inverted Turn", "inv_turn", ms_NoteArticulation_TurnInvertedWholeWhole),
    
    Articulation("Col Legno", "col_legno", ms_NoteArticulation_ColLegno),
    Articulation("Sul Tasto", "sur_tasto", ms_NoteArticulation_SulTasto),
    Articulation("Sul Ponticello", "sul_ponticello", ms_NoteArticulation_SulPonticello)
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
