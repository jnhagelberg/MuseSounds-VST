//
//  MidiViewerComponent.h
//  MUSE_SOUNDS_EXPLORER
//
//  Created by Jeff Hagelberg on 2/1/24.
//

#ifndef MidiViewerComponent_h
#define MidiViewerComponent_h

#include "../ScrollbarLinkedComponent.h"
#include <JuceHeader.h>
#include "../../midi/MuseSoundsEvent.h"
#include "../../midi/MidiData.h"
#include "MidiViewerComponentColorScheme.h"

class MidiViewerComponent;

/*
 * Ruler:
 
 *   +------+----------------+----------------+
 *   |      |1               |2               |
 *   |      |   |   |   |    |    |   |   |   |
 *   +------+----+---+---+---+----+---+---+---+
 *    |      |    |   |   |   |    |   |   |   |
 *  - thicker lines on beat
 */

/**
 Container component whose child's viewablw area is linked
 to the viewable area in a Viewport
 */


class MidiViewerComponentHeader : public juce::Component {
public:
    MidiViewerComponentHeader(MidiViewerComponent* parent);
    void paint (Graphics&) override;
    
    /**
     * Callback to perform the layout for the component
     */
    void resized() override;
    
private:
    MidiViewerComponent * parent;
};

class MidiViewerComponentBody : public juce::Component {
public:
    MidiViewerComponentBody(MidiViewerComponent* parent);
    void paint (Graphics& g) override;
    
    /**
     * Callback to perform the layout for the component
     */
    void resized() override;
private:
    MidiViewerComponent * m_parent;
    void paintBackground(ColorScheme &colorScheme, Graphics& g);
};

class MidiViewerComponentNoteNamePanel : public juce::Component {
public:
    MidiViewerComponentNoteNamePanel(MidiViewerComponent* parent);
    void paint (Graphics& g) override;
    
    /**
     * Callback to perform the layout for the component
     */
    void resized() override;
private:
    MidiViewerComponent * m_parent;
};


class MidiViewerComponent : public juce::Component {
public:
    
    MidiViewerComponent();
    virtual ~MidiViewerComponent() override;
    
    void paint (Graphics&) override;
    
    /**
     * Callback to perform the layout for the component
     */
    void resized() override;
private:
    friend class MidiViewerComponentBody;
    friend class MidiViewerComponentHeader;
    friend class MeasurePainter;
    friend class BodyMeasurePainter;
    friend class RulerMeasurePainter;
    friend class MidiViewerComponentNoteNamePanel;
    
   

    juce::Viewport bodyVp;
    MidiViewerComponentHeader header;
    ScrollbarLinkedComponent headerContainer;
    MidiViewerComponentBody body;
    ScrollbarLinkedComponent leftPanelContainer;
    MidiViewerComponentNoteNamePanel leftPanel;
    inline std::shared_ptr<MuseSoundsEvent> createTimeSignatureEvent(unsigned long long time, int beatsPerMeasure, int subdivisionQuantifier);
    inline std::shared_ptr<MuseSoundsEvent> createTempoEvent(unsigned long long time, double tempo);
    inline std::shared_ptr<MuseSoundsEvent> createNoteEvent(unsigned long long time, uint8 noteNumber, int length, uint8 velo);

    inline unsigned int getRowHeightInPixels();
    inline unsigned int getSamplesPerPixel();
    int samplesToPixels(uint64_t samples);
    int noteNumberToRowTopPixel(uint8 note);
    
    void paintRulerAndGrid(juce::Graphics &g);
    //the will be configurable in some way (probably as a scale factor)
    unsigned int m_rowHeight = 20;
    unsigned int m_measureWidth = 2500;//10000;//2500;
    
    const unsigned int rulerHeight = 20;
    const unsigned int subBeatTickHeight = 10;
    
    double m_sampleRate;
    const float DEFAULT_BEATS_PER_MINUTE = 80;
    const int DEFAULT_BEATS_PER_MEASURE = 4;
    MidiData midiData;
    static const PlaybackInfo DEFAULT_PLAYBACK_INFO;
    bool initialized = false;
    //time signature changes
    //rendering: process iterator of events from left to right
    //events include: note, time signature change, tempo change
    
};







#endif /* MidiViewerComponent_h */
