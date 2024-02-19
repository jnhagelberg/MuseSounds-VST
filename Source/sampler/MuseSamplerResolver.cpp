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

#include "MuseSamplerResolver.h"

#include <stdio.h>

/**
 * Locates and initializes the MuseSounds library
 */
void MuseSamplerResolver::init()
{
    Configuration* conf = ConfigurationFactory::getCurrentConfiguration();
    juce::File path = conf->getUserLibraryPath();
    if (path.exists()) {
        m_libHandler = std::make_shared<MuseSamplerLibHandler>(path);
        if (checkLibrary()) {
            return;
        }
    }

    // Use fallback
    path = conf->getFallbackPath();
    m_libHandler = std::make_shared<MuseSamplerLibHandler>(path);
    if (!checkLibrary()) {
        m_libHandler.reset();
    }
}

/**
 * Gets a pointer to the MuseSounds library
 */
MuseSamplerLibHandlerPtr MuseSamplerResolver::getMuseSoundsLibPointer() const
{
    if (!m_libHandler) {
        return nullptr;
    }
    return m_libHandler;
}

/**
 * Gets the version of the MuseSounds library
 */
String MuseSamplerResolver::version() const
{
    if (!m_libHandler) {
        return std::string();
    }

    return String::fromUTF8(m_libHandler->getVersionString()).toStdString();
}

/**
 * Checks whether MuseSounds was found
 */
bool MuseSamplerResolver::isInstalled() const
{
    if (m_libHandler) {
        return true;
    }

    return false;
}

/**
 * Checks whether the MuseSounds library is valid
 */
bool MuseSamplerResolver::checkLibrary() const
{
    if (!m_libHandler->isValid()) {
        std::cerr << "Incompatible MuseSampler library; ignoring";
        return false;
    }

    return true;
}
