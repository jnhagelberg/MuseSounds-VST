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

#ifndef InstrumentChangeListener_h
#define InstrumentChangeListener_h

#include "MuseSamplerInstrument.h"
#include "ArticulationType.h"

/**
 * Interface that allows components to be notified when the selected
 * instruments or articulations are changed
 */
class InstrumentChangeListener {
public:
    /** Destructor. */
    virtual ~InstrumentChangeListener() = default;

    virtual void onInstrumentChanged (const MuseSamplerInstrument &newInst) = 0;
    
    virtual void onArticulationsChanged(const std::unordered_set<Articulation> &articulations) = 0;
};

#endif /* InstrumentChangeListener_h */
