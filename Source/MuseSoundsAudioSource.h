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
#ifndef MuseSoundsAudioSource_h
#define MuseSoundsAudioSource_h

#include <JuceHeader.h>
#include "RealTimeMuseSampler.h"
#include "MSELogger.h"
#include "ISamplerLib.h"

class MuseSoundsAudioSource final : public AudioSource {
public:
    MuseSoundsAudioSource (MuseSamplerLibHandlerPtr ptr, std::shared_ptr<ISamplerLib> samplerLib);
    void prepareToPlay (int /*samplesPerBlockExpected*/, double sampleRate) override;
    RealTimeMuseSampler* getSampler();
    void releaseResources() override;
    void getNextAudioBlock (const AudioSourceChannelInfo& bufferToFill) override;
    MidiMessageCollector* getMidiCollector();
    MidiKeyboardState& getKeyboardState();
private:
    //==============================================================================
    // this collects real-time midi messages from the midi input device, and
    // turns them into blocks that we can process in our audio callback
    MidiMessageCollector midiCollector;
    static const MSELogger LOGGER;

    // this represents the state of which keys on our on-screen keyboard are held
    // down. When the mouse is clicked on the keyboard component, this object also
    // generates midi messages for this, which we can pass on to our synth.
    MidiKeyboardState keyboardState;

    // the synth itself!
    //MuseSamplerLibHandlerPtr libHandler;
    RealTimeMuseSampler sampler;
};

#endif /* MuseSoundsAudioSource_h */
