//
//  MidiViewerComponent.cpp
//  MuseSoundsExplorer
//
//  Created by Jeff Hagelberg on 2/1/24.
//

#include "MidiViewerComponent.h"
#include "Utilities.h"
#include "NoteEventQueue.h"
#include "MeasurePainter.h"


/* static */ const MidiViewerComponent::ColorScheme MidiViewerComponent::DARK_SCHEME = MidiViewerComponent::getDarkColorScheme();
/* static */ const MidiViewerComponent::ColorScheme MidiViewerComponent::LIGHT_SCHEME = MidiViewerComponent::getLightColorScheme();

/* static */ const PlaybackInfo MidiViewerComponent::DEFAULT_PLAYBACK_INFO(120, 4, 4);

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

    RulerMeasurePainter painter(this, parent);
    painter.paintMeasures(g);
}

void MidiViewerComponentHeader::resized() {
    repaint();
}


inline int  MidiViewerComponent::samplesToPixels(uint64_t samples) {
    return samples / getSamplesPerPixel();
}


MidiViewerComponentBody::MidiViewerComponentBody(MidiViewerComponent * parent) :
parent(parent) {
   
}

void MidiViewerComponentBody::paint(juce::Graphics &g) {
    paintBackground(g);
    
    std::shared_ptr<NoteEventQueue> events =  parent->midiData.getNoteEvents();
    MidiEventPtr ptr = nullptr;
    while((ptr = events->remove()) != nullptr) {
        //paint note event
    }
    
    //colors: R=2555, G = 255 - velo, B=0
}


void MidiViewerComponentBody::paintBackground(Graphics& g) {
    
    BodyMeasurePainter painter(this, parent);
    painter.paintMeasures(g);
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
    TimeSignatureInfo info;
    info.beatsPerMeasure = 4;
    info.subdivisionQuantifier = 4;
    event1.newTimeSignature = info;
    event1.positionInSamples = 0;
    event1.newTempo = 80;
    midiData.addEvent(event1);
    
    double sampleRate = 44100;
    midiData.setSampleRate(sampleRate);
    
    std::shared_ptr<MuseSoundsEvent> event0a = createTempoEvent(0, 80);
    midiData.addEvent(event0a);

    std::shared_ptr<MuseSoundsEvent> event0b = createTimeSignatureEvent(0, 4, 4);
    midiData.addEvent(event0b);
    
    std::shared_ptr<MuseSoundsEvent> event2 = createTimeSignatureEvent(132300, 3, 4); //measure 2 beat 0
    midiData.addEvent(event2);
    
    std::shared_ptr<MuseSoundsEvent> event3 = createTempoEvent(264600, 120); //measure 3 beat 1
    midiData.addEvent(event3);
    
    std::shared_ptr<MuseSoundsEvent> event4 = createTimeSignatureEvent(308700, 4, 4); //measure 4 beat 0
    midiData.addEvent(event4);
    
    std::shared_ptr<MuseSoundsEvent> event5 = createTempoEvent(441000, 60); //measure 6, beat 0
    midiData.addEvent(event5);

    std::shared_ptr<MuseSoundsEvent> event6 = createTimeSignatureEvent(441000, 6, 8); //measure 6, beat 0
    midiData.addEvent(event6);

    std::shared_ptr<MuseSoundsEvent> event7 = createTempoEvent(705600, 120); //measure 7, beat 0
    midiData.addEvent(event7);

    std::shared_ptr<MuseSoundsEvent> event8 = createTempoEvent(926100, 80); //measure 10, beat 0
    TimeSignatureInfo tsInfo1;
    tsInfo1.beatsPerMeasure = 4;
        
    event8->newTimeSignature = tsInfo1;
    midiData.addEvent(event8);
    
    
    std::shared_ptr<MuseSoundsEvent> event9 = createTempoEvent(100926100, 120); //measure 10, beat 0
    TimeSignatureInfo tsInfo2;
    tsInfo2.beatsPerMeasure = 4;
    event9->newTimeSignature = tsInfo2;
    midiData.addEvent(event9);
        
    std::shared_ptr<MuseSoundsEvent> event10 = createNoteEvent(0, 5, 1000, 20); //measure 10, beat 0
    midiData.addEvent(event10);
        
    std::shared_ptr<MuseSoundsEvent> event11 = createNoteEvent(0, 6, 1000, 100); //measure 10, beat 0
    midiData.addEvent(event11);
       
    std::shared_ptr<MuseSoundsEvent> event12 = createNoteEvent(0, 10, 1000, 255); //measure 10, beat 0
    midiData.addEvent(event12);
        
        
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

inline std::shared_ptr<MuseSoundsEvent> MidiViewerComponent::createTimeSignatureEvent(unsigned long long time, int beatsPerMeasure, int subdivisionQuantifier) {
    std::shared_ptr<MuseSoundsEvent> event = std::make_shared<MuseSoundsEvent>();
    event->positionInSamples = time;
    TimeSignatureInfo tsInfo;
    tsInfo.beatsPerMeasure = beatsPerMeasure;
    tsInfo.subdivisionQuantifier = subdivisionQuantifier;
    event->newTimeSignature = tsInfo;
    return event;
}

inline std::shared_ptr<MuseSoundsEvent> MidiViewerComponent::createTempoEvent(unsigned long long time, double tempo) {
    std::shared_ptr<MuseSoundsEvent> event = std::make_shared<MuseSoundsEvent>();
    event->positionInSamples = time;
    event->newTempo = tempo;
    return event;
}


inline std::shared_ptr<MuseSoundsEvent> MidiViewerComponent::createNoteEvent(unsigned long long time, uint8 noteNumber, int length, uint8 velo) {
    std::shared_ptr<MuseSoundsEvent> event = std::make_shared<MuseSoundsEvent>();
    NoteInfo info;
    info.lengthInSamples = length;
    info.noteNumber= noteNumber;
    info.velocity = velo;
    event->noteInfo = info;
    return event;
}

MidiViewerComponent::~MidiViewerComponent() {
    
}

void MidiViewerComponent::paint (juce::Graphics& g)  {
    //paint the background of the component
   // g.fillAll (mse::getUIColourIfAvailable (LookAndFeel_V4::ColourScheme::UIColour::windowBackground));
    g.fillAll(Colours::white);
    
    //draw borders on ediges
    g.setColour(Colours::black);
    g.drawLine(0,          0,          0, getHeight(), .1);
    g.drawLine(getWidth(), 0, getWidth(), getHeight(), .1);
    g.drawLine(0,          0,             getWidth(), 0, .1);
    g.drawLine(0,          getHeight(),   getWidth(), getHeight(), .1);
    
    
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
    int idealWidth = lastSampleNumber / getSamplesPerPixel();
    header.setBounds(0, 0, idealWidth, getRowHeightInPixels());
    
    int rowHeight = getRowHeightInPixels();
    bodyVp.setBounds(0, rowHeight, getWidth(), getHeight() - rowHeight);
    
    //set to what the size would be if the whole thing was shown
    int idealBodyHeight = 10000; //TBD
    body.setBounds(0, 0, idealWidth, idealBodyHeight);
}
