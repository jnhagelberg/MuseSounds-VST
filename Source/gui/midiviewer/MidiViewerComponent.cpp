//
//  MidiViewerComponent.cpp
//  MuseSoundsExplorer
//
//  Created by Jeff Hagelberg on 2/1/24.
//

#include "MidiViewerComponent.h"
#include "MeasurePainter.h"
#include "../../utils/Utilities.h"
#include "../../midi/NoteEventQueue.h"


/* static */ const PlaybackInfo MidiViewerComponent::DEFAULT_PLAYBACK_INFO(120, 4, 4);

MidiViewerComponentNoteNamePanel::MidiViewerComponentNoteNamePanel(MidiViewerComponent * parent) :
m_parent(parent) {
    
}

void MidiViewerComponentNoteNamePanel::paint(Graphics &g ) {
    g.fillAll(ColorSchemes::getCurrentColorScheme().rulerBackgroundColor);
    for(uint8 i = 0 ; i < 128; i++) {
        int x = 0;
        int y = m_parent->noteNumberToRowTopPixel(i);
        String noteName = MidiMessage::getMidiNoteName(i, false, true, 4);
        g.drawText(noteName, x, y, getWidth() - 1, m_parent->m_rowHeight, Justification::right);
    }
}

void MidiViewerComponentNoteNamePanel::resized() {
    repaint();
}


MidiViewerComponentHeader::MidiViewerComponentHeader(MidiViewerComponent * parent) :
m_parent(parent) {
    
}

void MidiViewerComponentHeader::paint(juce::Graphics &g) {
    ColorScheme scheme = ColorSchemes::getCurrentColorScheme();

    //fill ruler area
    g.fillAll (scheme.rulerBackgroundColor);

    RulerMeasurePainter painter(this, m_parent);
    painter.paintMeasures(g);
    
    g.setColour(Colours::black);
    g.drawLine(0, getHeight(), getWidth(), getHeight(), 1.0);
}

void MidiViewerComponentHeader::resized() {
    repaint();
}


int MidiViewerComponent::samplesToPixels(uint64_t samples) const {
    return static_cast<int>(samples / getSamplesPerPixel());
}


MidiViewerComponentBody::MidiViewerComponentBody(MidiViewerComponent * parent) :
m_parent(parent) {
   
}

void MidiViewerComponentBody::paint(juce::Graphics &g) {
    
    g.setColour(Colours::black);
    g.drawLine(0, 0, getWidth(), 0, 1.0);
    ColorScheme scheme = ColorSchemes::getCurrentColorScheme();
    paintBackground(scheme, g);
    
    
    std::shared_ptr<NoteEventQueue> events =  m_parent->midiData.getNoteEvents();
    MidiEventPtr ptr = nullptr;
    while((ptr = events->remove()) != nullptr) {
        //paint note event
        uint64_t startSample = ptr->positionInSamples;
        int x = m_parent->samplesToPixels(startSample);
        int width = m_parent->samplesToPixels(ptr->noteInfo->lengthInSamples);
        int y = m_parent->noteNumberToRowTopPixel(ptr->noteInfo->noteNumber);
        int height = m_parent->m_rowHeight;
        Colour color(255, 255-ptr->noteInfo->velocity, 255);
        g.setColour(color);
        g.fillRect(x, y, width, height);
        
    }
    
    //colors: R=2555, G = 255 - velo, B=0
}


void MidiViewerComponentBody::paintBackground(ColorScheme &scheme, Graphics& g) {
    
    //paint rows
    for(int i = 0 ; i < 128; i++) {
        Colour rowColor = i % 2 == 0 ? scheme.measureRowBackgroundColor : scheme.measureRowAltBackgroundColour;
        g.setColour(rowColor);
        int x = 0;
        int y = m_parent->noteNumberToRowTopPixel(i);
        g.fillRect(x, y, getWidth(), m_parent->m_rowHeight);
    }
    
    BodyMeasurePainter painter(this, m_parent);
    painter.paintMeasures(g);
}

void MidiViewerComponentBody::resized() {
    repaint();
}



MidiViewerComponent::MidiViewerComponent() :
    body(this),
    header(this),
    leftPanel(this),
    headerContainer(bodyVp, true, false),
    leftPanelContainer(bodyVp, false, true) {

    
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
    tsInfo1.subdivisionQuantifier = 4;        
    event8->newTimeSignature = tsInfo1;
    midiData.addEvent(event8);
    
    
    std::shared_ptr<MuseSoundsEvent> event9 = createTempoEvent(100926100, 120); //measure 10, beat 0
    TimeSignatureInfo tsInfo2;
    tsInfo2.beatsPerMeasure = 4;
    tsInfo2.subdivisionQuantifier = 4;
    event9->newTimeSignature = tsInfo2;
    midiData.addEvent(event9);
        
    std::shared_ptr<MuseSoundsEvent> event10 = createNoteEvent(0, 5, 10000, 20); //measure 10, beat 0
    midiData.addEvent(event10);
        
    std::shared_ptr<MuseSoundsEvent> event11 = createNoteEvent(0, 6, 10000, 100); //measure 10, beat 0
    midiData.addEvent(event11);
       
    std::shared_ptr<MuseSoundsEvent> event12 = createNoteEvent(0, 10, 10000, 255); //measure 10, beat 0
    midiData.addEvent(event12);
        

    bodyVp.setViewedComponent( &body, false);
    headerContainer.setScrolledComponent(&header);

    //TODO: add mouse listener, zoom in/out on mouse events
   //bodyVp.addMouseListener(<#MouseListener *newListener#>, <#bool wantsEventsForAllNestedChildComponents#>)
    //TODO: add keyboard listener, zoom in on "+", zoom out on "-"
        
    //TODO: register changed listener with MidiData.  Repaint on change
        
    bodyVp.setScrollBarsShown(true, true);
    bodyVp.setScrollOnDragMode( juce::Viewport::ScrollOnDragMode::all);
    
    //top note number = A2 (44)

    leftPanelContainer.setScrolledComponent(&leftPanel);

    addAndMakeVisible(headerContainer);
    addAndMakeVisible(bodyVp);
    addAndMakeVisible(leftPanelContainer);
}

int MidiViewerComponent::noteNumberToRowTopPixel(uint8 note) const {
    return getRowHeightInPixels() * note;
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
    event->positionInSamples = time;
    event->noteInfo = info;
    return event;
}

MidiViewerComponent::~MidiViewerComponent() {
    
}

void MidiViewerComponent::paint (juce::Graphics& g)  {
    g.fillAll(ColorSchemes::getCurrentColorScheme().rulerBackgroundColor);
}

inline int MidiViewerComponent::getRowHeightInPixels() const {
    return m_rowHeight;
}

inline int MidiViewerComponent::getSamplesPerPixel() const {
    return m_measureWidth;
}

/**
 * Callback to perform the layout for the component
 */
void MidiViewerComponent::resized() {
    
    int headerHeight = getRowHeightInPixels();
    int leftPanelWidth = 30;

    //set to what the size would be if the whole thing was shown
    int idealMidiDataHeight = 128 * m_rowHeight;
    uint64_t lastSampleNumber = midiData.getLastEventTimestamp();
    int idealMidiDataWidth = samplesToPixels(lastSampleNumber);
    if (! initialized) {
        body.setBounds(0, 0, idealMidiDataWidth, idealMidiDataHeight);
        header.setBounds(0, 0, idealMidiDataWidth, m_rowHeight);
        leftPanel.setBounds(0, 0, leftPanelWidth, idealMidiDataHeight);
        bodyVp.setViewPosition(0,noteNumberToRowTopPixel(44));
        initialized = true;
    }
    int actualMidiDataWidth = getWidth() - leftPanelWidth;
    int actualMidiDataHeight = getHeight() - headerHeight;

    leftPanelContainer.setBounds(0, headerHeight, leftPanelWidth, actualMidiDataHeight);
    headerContainer.setBounds(leftPanelWidth, 0, actualMidiDataWidth, headerHeight);
    bodyVp.setBounds(leftPanelWidth, headerHeight, actualMidiDataWidth, actualMidiDataHeight);


}
