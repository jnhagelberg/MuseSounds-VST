/*
 * SPDX-License-Identifier: GPL-3.0-only
 * MuseScore-CLA-applies
 *
 * MuseScore
 * Music Composition & Notation
 *
 * Copyright (C) 2022 MuseScore BVBA and others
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
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#ifndef MU_MUSESAMPLER_MUSESAMPLERRESOLVER_H
#define MU_MUSESAMPLER_MUSESAMPLERRESOLVER_H

#include "libhandler.h"
#include "ConfigurationFactory.h"
#include "MuseSamplerInstrument.h"

/**
 * Resolves the MuseSounds library
 */
class MuseSamplerResolver {
public:
    
    /**
     * Locates and initializes the MuseSounds library
     */
    void init();

    /**
     * Gets a pointer to the MuseSounds library
     */
    MuseSamplerLibHandlerPtr getMuseSoundsLibPointer() const;
    
    /**
     *  Reads the list of available instruments from the MuseSounds library
     */
    static InstrumentList readInstrumentList(MuseSamplerLibHandlerPtr lib);
     
     /**
      * Gets the avaiilable instruments, grouped by MuseSounds package
      */
    static InstrumentGroupings getGroupedInstruments(MuseSamplerLibHandlerPtr lib);
    
    /**
     * Gets the version of the MuseSounds library
     */
    String version() const;
    
    /**
     * Checks whether MuseSounds was found
     */
    bool isInstalled() const;

private:
    
    /**
     * Checks whether the MuseSounds library is valid
     */
    bool checkLibrary() const;

    Configuration* config;
    MuseSamplerLibHandlerPtr m_libHandler = nullptr;
};

#endif // MU_MUSESAMPLER_MUSESAMPLERRESOLVER_H
