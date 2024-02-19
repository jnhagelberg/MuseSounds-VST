/*
 * SPDX-License-Identifier: GPL-3.0-only
 * MuseScore-CLA-applies
 *
 * MuseScore
 * Music Composition & Notation
 *
 * Copyright (C) 2021 MuseScore BVBA and others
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
#include "version.h"
#include <array>
//#include "log.h"
#include <JuceHeader.h>

Version::Version(int major, int minor, int patch) {
    m_major = major;
    m_minor = minor;
    m_patch = patch;
}

int Version::majorVersion() const
{
    return m_major;
}

int Version::minorVersion() const
{
    return m_minor;
}

int Version::patchVersion() const
{
    return m_patch;
}


juce::String Version::toString()
{
    return String(m_major) + "." + String(m_minor) + "." + String(m_patch);
}

bool Version::operator <(const Version& other) const
{
    if (m_major > other.majorVersion()) {
        return false;
    } else if (m_major == other.majorVersion()) {
        if (m_minor > other.minorVersion()) {
            return false;
        } else if (m_minor == other.minorVersion()) {
            if (m_patch > other.patchVersion()) {
                return false;
            } else if (m_patch == other.patchVersion()) {
                return false;
            }
        }
    }

    return true;
}

bool Version::operator ==(const Version& other) const
{
    return m_major == other.majorVersion()
           && m_minor == other.minorVersion()
           && m_patch == other.patchVersion();
}

bool Version::operator <=(const Version& other) const
{
    if (operator ==(other)) {
        return true;
    }

    return operator <(other);
}

