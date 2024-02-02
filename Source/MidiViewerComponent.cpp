//
//  MidiViewerComponent.cpp
//  MuseSoundsExplorer
//
//  Created by Jeff Hagelberg on 2/1/24.
//

#include "MidiViewerComponent.h"
#include "Utilities.h"


MidiViewerComponent::MidiViewerComponent() {
    
    //for now add some test data
    midiData.lengthInSamples = 50000;
    m_sampleRate = 480000;
    
    MidiEvent event1;
    event1.newBeatsPerMeasure = 4;
    event1.positionInSamples = 0;
    event1.newTempo = 80;
    midiData.events.push_back(event1);
}

MidiViewerComponent::~MidiViewerComponent() {
    
}

void MidiViewerComponent::paint (juce::Graphics& g)  {
    
    
    //Rectangle<float> bounds = getLocalBounds();
    g.fillAll (Colours::whitesmoke);
  
    unsigned int rulerY = getRowHeightInPixels();
    g.setColour(Colours::black);
    float rulerLineThickness = 0.3f;
    g.drawLine(0,rulerY, getWidth(), rulerY);
    
    
    //iterate through beats
    int curBeatsPerMeasure = DEFAULT_BEATS_PER_MEASURE;
    int curBeatsPerMinute = DEFAULT_BEATS_PER_MINUTE;
    
    Rectangle<int> viewableArea;
    if (m_containingViewPort == nullptr) {
        viewableArea = m_containingViewPort->getViewArea();
    }
    else {
        viewableArea = getLocalBounds();
    }
    
    float startSample = viewableArea.getY() * getSamplesPerPixel();
    float stamples = startMeasure *
    //determine tempo and beats per measure at the location of the start measure
    std::vector<MidiEvent>::iterator pos = findLastEventBefore(<#unsigned long long positionInSamples#>)
    
}

std::vector<MidiEvent>::iterator MidiViewerComponent::findLastEventBefore(unsigned long long positionInSamples) {

}

PlaybackInfo MidiViewerComponent::getPlaybackInfo(std::vector<const MidiEvent>::iterator currentPosition) {
   
}

inline unsigned int MidiViewerComponent::getRowHeightInPixels() {
    return m_rowHeight;
}
inline unsigned int MidiViewerComponent::getSamplesPerPixel() {
    return m_measureWidth;
}
/**
 * Callback to perform the layout for the component
 */
void MidiViewerComponent::resized() {
    repaint();
}
