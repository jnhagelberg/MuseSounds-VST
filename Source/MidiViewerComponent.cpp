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

MidiViewerComponentHeader::MidiViewerComponentHeader(MidiViewerComponent * parent) :
parent(parent) {
    
}

void MidiViewerComponentHeader::paint(juce::Graphics &g) {
    MidiViewerComponent::ColorScheme scheme = parent->getCurrentColorScheme();

    //fill ruler area
    g.fillAll (scheme.rulerBackgroundColor);


    //fill note area

    unsigned int rulerY = getHeight();
    g.setColour(scheme.measureRowBackgroundColor);
    g.fillRect(0, rulerY, getWidth(), getHeight());

    float rulerLineThickness = 0.3f;
    float measureBarThickness = 2.0f;
    float wholeBeatThickness = 1.0f;

    g.setColour(scheme.rulerBottomLineColor);
    g.drawLine(0, rulerY, getWidth(), rulerY);


    uint64_t lastSampleNumber = parent->midiData.getLastEventTimestamp();
    std::shared_ptr<BeatIterator> beatIt = parent->midiData.getBeatIterator(parent->DEFAULT_PLAYBACK_INFO);
    int measureNumber = 0;
    int endOfLastMeasureLabelX = 0;
    while(beatIt->getSampleNumber() <= lastSampleNumber) {
        uint64_t curSampleNumber = beatIt->getSampleNumber();
        int pixelForSample = curSampleNumber / parent->getSamplesPerPixel();
        int curMeasureNumber = beatIt->getMeasureNumber();
        double beat = beatIt->getElapsedBeatsInMeasure();
        bool isWholeBeat = std::abs(beat - static_cast<int>(beat)) < .00001;
        if (curMeasureNumber != measureNumber) {
           
            //we are at the start of a new measure.  Draw thick vertical line
            Font f;
            g.setFont(f);
       
            //draw measure number
            String measureNumString = String(curMeasureNumber);
            int textWidth = f.getStringWidth(measureNumString) + 2;
            int textX = pixelForSample + 3;
            //only draw measure number if it does not overlap with the previous one
            if (textX > endOfLastMeasureLabelX) {
                g.setColour(scheme.measureLineColour);
                g.drawLine(pixelForSample, 0, pixelForSample, getHeight(), measureBarThickness);
                g.setColour(scheme.measureNumberColor);
                g.drawText(measureNumString, textX, 0, textWidth, getHeight(), Justification::left);
                endOfLastMeasureLabelX = textX + textWidth;
            }
            measureNumber = curMeasureNumber;
        }
        else if(isWholeBeat) {
            //draw portion from top of ruler down
            g.setColour(scheme.wholeBeatLineColur);
            g.drawLine(pixelForSample, getHeight(), pixelForSample, getHeight(), wholeBeatThickness);
        }
        beatIt->advanceUsingBeats(.25);
    }
}

void MidiViewerComponentHeader::resized() {
    repaint();
}

MidiViewerComponentBody::MidiViewerComponentBody(MidiViewerComponent * parent) :
parent(parent) {
   
}

void MidiViewerComponentBody::paint(juce::Graphics &g) {
    
    //TODO: make these constants
    float rulerLineThickness = 0.3f;
    float measureBarThickness = 2.0f;
    float wholeBeatThickness = 1.0f;
    
    //draw background
    MidiViewerComponent::ColorScheme scheme = parent->getCurrentColorScheme();
    
    std::shared_ptr<BeatIterator> beatIt = parent->midiData.getBeatIterator(parent->DEFAULT_PLAYBACK_INFO);
    int measureNumber = 0;
    uint64_t lastSampleNumber = parent->midiData.getLastEventTimestamp();

    while(beatIt->getSampleNumber() <= lastSampleNumber) {
        uint64_t curSampleNumber = beatIt->getSampleNumber();
        int pixelForSample = curSampleNumber / parent->getSamplesPerPixel();
        int curMeasureNumber = beatIt->getMeasureNumber();
        double beat = beatIt->getElapsedBeatsInMeasure();
        bool isWholeBeat = std::abs(beat - static_cast<int>(beat)) < .00001;
        if (curMeasureNumber != measureNumber) {
            g.setColour(scheme.measureLineColour);
            //we are at the start of a new measure.  Draw thick vertical line
            g.drawLine(pixelForSample, 0, pixelForSample, getHeight(), measureBarThickness);
            //draw measure number
            //String measureNumString = String(curMeasureNumber);
            //g.setColour(scheme.measureNumberColor);
            //g.drawText(measureNumString, pixelForSample + 3, 0, 100, rulerY, Justification::left);
            measureNumber = curMeasureNumber;
        }
        else if(isWholeBeat) {
            //draw portion from top of ruler down
            g.setColour(scheme.wholeBeatLineColur);
            g.drawLine(pixelForSample, 0, pixelForSample, getHeight(), wholeBeatThickness);
        }
        beatIt->advanceUsingBeats(.25);
    }
}


void MidiViewerComponentBody::resized() {
    repaint();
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


MidiViewerComponent::MidiViewerComponent() :
    body(this),
    header(this) {

    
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
    midiData.addEvent(event9);
    
   // headerVp.setViewedComponent( &header, false);
    bodyVp.setViewedComponent( &body, false);

   // headerVp.setScrollBarsShown(false, false);
    bodyVp.setScrollBarsShown(true, true);
    bodyVp.setScrollOnDragEnabled(true);
    bodyVp.getHorizontalScrollBar().addListener(this);

    addAndMakeVisible(header);
    addAndMakeVisible(bodyVp);
}

//called when body horizontal scrollbar is moved
void MidiViewerComponent::scrollBarMoved (ScrollBar* bodyScrollbar, double newRangeStart) {

    int calculatedNewRangeStart = static_cast<int>(newRangeStart)*-1;
    header.setTopLeftPosition(calculatedNewRangeStart, 0);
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
    //paint the background of the component
   // g.fillAll (mse::getUIColourIfAvailable (LookAndFeel_V4::ColourScheme::UIColour::windowBackground));
    g.fillAll(Colours::white);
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
    
    uint64_t lastSampleNumber = midiData.getLastEventTimestamp();
    bodyVp.setBounds(0, getRowHeightInPixels(), getWidth(), getHeight() - getRowHeightInPixels());
    
    int idealWidth = lastSampleNumber / getSamplesPerPixel();
    //set to what the size would be if the whole thing was shown
    header.setBounds(0, 0, idealWidth, getRowHeightInPixels());
    int idealBodyHeight = 10000; //TBD
    body.setBounds(0, 0, idealWidth, idealBodyHeight);
    
    //   headerVp.setBounds(0, 0, getWidth(), getRowHeightInPixels());
}
