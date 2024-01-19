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
    void handleSustainOnEvent(const int sampleNumber) override;
    void handleSustainOffEvent(const int sampleNumber) override;
    void processManualPlaybackPositionChange() override;
private:
    static MSELogger LOGGER;
    std::unordered_set<int> m_sustainedNotes;
    bool m_sustainOn = false;
    void turnOffNote(int sampleNumber, int midiNoteNumber);
    void clearActiveNoteCounter();
    //active counter note counter -- needed for handling cases where
    //midi events overlap
    //eg c1 : T0 ---> T10 AND c1: T0 ---> T5
    //in this case, at T=5 we should not turn off the note
    //since there is a concurrent note that lasts until T=10.
    int m_activeNoteCounter[127];
};

#endif /* MuseSampler_h */
