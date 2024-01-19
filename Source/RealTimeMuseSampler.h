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
#ifndef MuseSampler_h
#define MuseSampler_h

#include "libhandler.h"
#include <JuceHeader.h>
#include "AbstractMuseSampler.h"
#include "MSELogger.h"

class RealTimeMuseSampler: public AbstractMuseSampler {
public:
    RealTimeMuseSampler(std::shared_ptr<ISamplerLib> lib);
    ~RealTimeMuseSampler() override ;
protected:
    void handleMidiNoteOnNoteOff(const AudioPlayHead* playHead, const int sampleNumber, const juce::MidiMessage& message) override;
private:
    static MSELogger LOGGER;
};

#endif /* MuseSampler_h */
