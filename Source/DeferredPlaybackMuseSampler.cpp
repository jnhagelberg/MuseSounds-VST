//
//  DeferredPlaybackMuseSampler.cpp
//  MuseSoundsExplorer
//
//  Created by Jeff Hagelberg on 1/4/24.
//  Copyright © 2024 JUCE. All rights reserved.
//

#include "DeferredPlaybackMuseSampler.h"

DeferredPlaybackMuseSampler::DeferredPlaybackMuseSampler(MuseSamplerLibHandlerPtr rawLib, std::shared_ptr<ISamplerLib> samplerLib) : AbstractMuseSampler{rawLib, samplerLib} {
    
}

DeferredPlaybackMuseSampler::~DeferredPlaybackMuseSampler() {
    
}

//plan:
//1 - remove items for selected range from MuseSoundsEventBuffer.  Add those note on/note offs
//2 - add items for same range in specified midi data to generator to update buffer

//Questions - how much is in midi buffer?  Can we add the entire thing?



//best case incoming midi buffer has note off events for all note
//on events.  In that case, can play that bit in real time

//looks like it is safest to use the sample position field in the
//message metadata for accurate time keeping:

//auto midiIterator = midiData.findNextSamplePosition (startSample);
//MidiBufferIterator MidiBuffer::findNextSamplePosition (int samplePosition) const noexcept
//{
//    return std::find_if (cbegin(), cend(), [&] (const MidiMessageMetadata& metadata) noexcept
//    {
//        return metadata.samplePosition >= samplePosition;
//    });
//}
//const auto metadata = *midiIterator;
//const int samplesToNextMidiMessage = metadata.samplePosition - startSample;

void DeferredPlaybackMuseSampler::handleMidiNoteOnNoteOff(const juce::MidiMessage& message) {
    int midiNoteNumber = message.getNoteNumber();
    float velocity = message.getFloatVelocity();

    if (message.isNoteOn()) {

        ms_AuditionStartNoteEvent_2 auditionEvent;
        auditionEvent._articulation = m_selectedArticulations;
        auditionEvent._dynamics = velocity;
        auditionEvent._pitch = midiNoteNumber;
        auditionEvent._offset_cents = 0;
        bool result = m_rawSamplerLib->startAuditionNote(m_sampler, m_track, auditionEvent);
        if (result) {
            std::cerr << "Started audition event" << "\n";
        }
        else {
            std::cerr << "Unable to start audition event" << "\n";
            
        }
    }
    if (message.isNoteOff()) {
        ms_AuditionStopNoteEvent event;
        event._pitch = midiNoteNumber;
        ms_Result result = m_rawSamplerLib->stopAuditionNote(m_sampler, m_track, event);
        
        if(result == ms_Result::ms_Result_OK) {
            std::cerr << "Stopped audition event" << "\n";
        }
        else {
            std::cerr << "Unable to stop audition event" << result << "\n";
        }
    }
}
