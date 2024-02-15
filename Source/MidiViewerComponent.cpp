//
//  MidiViewerComponent.cpp
//  MuseSoundsExplorer
//
//  Created by Jeff Hagelberg on 2/1/24.
//

#include "MidiViewerComponent.h"
#include "Utilities.h"


/* static */ const MidiViewerComponent::ColorScheme MidiViewerComponent::DARK_SCHEME = MidiViewerComponent::getDarkColorScheme();
/* static */ const MidiViewerComponent::ColorScheme MidiViewerComponent::LIGHT_SCHEME = MidiViewerComponent::getLightColorScheme();

/* static */ const PlaybackInfo MidiViewerComponent::DEFAULT_PLAYBACK_INFO(80, 4);

/* static */ const MidiViewerComponent::ColorScheme MidiViewerComponent::getDarkColorScheme() {
    //for now
    return getLightColorScheme();
}

const MidiViewerComponent::ColorScheme & MidiViewerComponent::getCurrentColorScheme() {
    if (Desktop::getInstance().isDarkModeActive()) {
        return DARK_SCHEME;
    }
    return LIGHT_SCHEME;
}

/* static */ const MidiViewerComponent::ColorScheme MidiViewerComponent::getLightColorScheme() {
    ColorScheme scheme;
    scheme.wholeBeatLineColur =  Colour(217, 217, 217); //light gray
    //scheme.rulerBackgroundColor = Colour(208, 224, 227);
    scheme.rulerBackgroundColor = Colour(183, 213, 159);
    scheme.measureLineColour = Colours::black;
    scheme.measureNumberColor = Colours::black;
    scheme.measureRowBackgroundColor = Colour(243, 243, 243);
    scheme.measureRowAltBackgroundColour = Colour(250, 250, 250);
    //scheme.pitchSeparatorLineColor = Colour(217, 217, 217);
    scheme.pitchSeparatorLineColor = Colours::transparentWhite;
    scheme.rulerBottomLineColor = Colours::black;

    return scheme;
}


MidiViewerComponent::MidiViewerComponent() {
    
    //for now add some test data
    m_sampleRate = 480000;
    
    MuseSoundsEvent event1;
    event1.newBeatsPerMeasure = 4;
    event1.positionInSamples = 0;
    event1.newTempo = 80;
    midiData.addEvent(event1);
    
    double sampleRate = 44100;
    midiData.setSampleRate(sampleRate);
    
    std::shared_ptr<MuseSoundsEvent> event0a = createTempoEvent(0, 80);
    midiData.addEvent(event0a);

    std::shared_ptr<MuseSoundsEvent> event0b = createTimeSignatureEvent(0, 4);
    midiData.addEvent(event0b);
    
    std::shared_ptr<MuseSoundsEvent> event2 = createTimeSignatureEvent(132300, 3); //measure 2 beat 0
    midiData.addEvent(event2);
    
    std::shared_ptr<MuseSoundsEvent> event3 = createTempoEvent(264600, 120); //measure 3 beat 1
    midiData.addEvent(event3);
    
    std::shared_ptr<MuseSoundsEvent> event4 = createTimeSignatureEvent(308700, 4); //measure 4 beat 0
    midiData.addEvent(event4);
    
    std::shared_ptr<MuseSoundsEvent> event5 = createTempoEvent(441000, 60); //measure 6, beat 0
    midiData.addEvent(event5);

    std::shared_ptr<MuseSoundsEvent> event6 = createTimeSignatureEvent(441000, 6); //measure 6, beat 0
    midiData.addEvent(event6);

    std::shared_ptr<MuseSoundsEvent> event7 = createTempoEvent(705600, 120); //measure 7, beat 0
    midiData.addEvent(event7);

    std::shared_ptr<MuseSoundsEvent> event8 = createTempoEvent(926100, 80); //measure 10, beat 0
    event8->newBeatsPerMeasure = 4;
    midiData.addEvent(event8);
    
    
    std::shared_ptr<MuseSoundsEvent> event9 = createTempoEvent(100926100, 120); //measure 10, beat 0
    event9->newBeatsPerMeasure = 4;
    
}

inline std::shared_ptr<MuseSoundsEvent> MidiViewerComponent::createTimeSignatureEvent(unsigned long long time, int beatsPerMeasure) {
    std::shared_ptr<MuseSoundsEvent> event = std::make_shared<MuseSoundsEvent>();
    event->positionInSamples = time;
    event->newBeatsPerMeasure = beatsPerMeasure;
    return event;
}

inline std::shared_ptr<MuseSoundsEvent> MidiViewerComponent::createTempoEvent(unsigned long long time, double tempo) {
    std::shared_ptr<MuseSoundsEvent> event = std::make_shared<MuseSoundsEvent>();
    event->positionInSamples = time;
    event->newTempo = tempo;
    return event;
}

MidiViewerComponent::~MidiViewerComponent() {
    
}

void MidiViewerComponent::paint (juce::Graphics& g)  {
    
//    if (m_containingViewPort == nullptr) {
//        viewableArea = m_containingViewPort->getViewArea();
//    }
//    else {
//        viewableArea = getLocalBounds();
//    }
    
//    float startSample = viewableArea.getY() * getSamplesPerPixel();
    //float stamples = startMeasure *
    //determine tempo and beats per measure at the location of the start measure
  //  std::vector<MidiEvent>::iterator pos = findLastEventBefore(<#unsigned long long positionInSamples#>)
    paintRulerAndGrid(g);
    
}

//dark theme


//light theme

void MidiViewerComponent::paintRulerAndGrid(juce::Graphics &g) {

    ColorScheme scheme = getCurrentColorScheme();

    //fill ruler area
    g.fillAll (scheme.rulerBackgroundColor);
  

    //fill note area
    
    unsigned int rulerY = getRowHeightInPixels();
    g.setColour(scheme.measureRowBackgroundColor);
    g.fillRect(0, rulerY, getWidth(), getHeight());

    float rulerLineThickness = 0.3f;
    float measureBarThickness = 2.0f;
    float wholeBeatThickness = 1.0f;
    
    g.setColour(scheme.rulerBottomLineColor);
    g.drawLine(0, rulerY, getWidth(), rulerY);
    
    
    uint64_t lastSampleNumber = midiData.getLastEventTimestamp();
    std::shared_ptr<BeatIterator> beatIt = midiData.getBeatIterator(DEFAULT_PLAYBACK_INFO);
    int measureNumber = 0;
    
    while(beatIt->getSampleNumber() <= lastSampleNumber) {
        uint64_t curSampleNumber = beatIt->getSampleNumber();
        int pixelForSample = curSampleNumber / getSamplesPerPixel();
        int curMeasureNumber = beatIt->getMeasureNumber();
        double beat = beatIt->getElapsedBeatsInMeasure();
        bool isWholeBeat = std::abs(beat - static_cast<int>(beat)) < .00001;
        if (curMeasureNumber != measureNumber) {
            g.setColour(scheme.measureLineColour);
            //we are at the start of a new measure.  Draw thick vertical line
            g.drawLine(pixelForSample, 0, pixelForSample, getHeight(), measureBarThickness);
            //draw measure number
            String measureNumString = String(curMeasureNumber);
            g.setColour(scheme.measureNumberColor);
            g.drawText(measureNumString, pixelForSample + 3, 0, 100, rulerY, Justification::left);
            measureNumber = curMeasureNumber;
        }
        else if(isWholeBeat) {
            //draw portion from top of ruler down
            g.setColour(scheme.wholeBeatLineColur);
            g.drawLine(pixelForSample, rulerY, pixelForSample, getHeight(), wholeBeatThickness);
        }
        beatIt->advanceUsingBeats(.25);
    }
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
