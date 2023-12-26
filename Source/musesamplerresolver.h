/*
 * SPDX-License-Identifier: GPL-3.0-only
 * MuseScore-CLA-applies
 *
 * MuseScore
 * Music Composition & Notation
 *
 * Copyright (C) 2022 MuseScore BVBA and others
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
#include "musesamplerconfiguration.h"
#include "MuseSamplerInstrument.h"


class MuseSamplerResolver {
public:
    void init();

    MuseSamplerLibHandlerPtr resolveSynth() const;
    static InstrumentList resolveResources(MuseSamplerLibHandlerPtr lib);
    static InstrumentsByCategory getGroupedInstruments(MuseSamplerLibHandlerPtr lib);
    String version() const;
    bool isInstalled() const;

    float defaultReverbLevel(const String& instrumentSoundId) const;

private:
    bool checkLibrary() const;
    bool isVersionSupported() const;

    juce::String buildMuseInstrumentId(const juce::String& category, const juce::String& name, int uniqueId) const;
    MuseSamplerConfiguration config;
    MuseSamplerLibHandlerPtr m_libHandler = nullptr;
};

#endif // MU_MUSESAMPLER_MUSESAMPLERRESOLVER_H
