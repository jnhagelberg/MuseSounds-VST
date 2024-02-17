//
//  MidiViewerComponent.h
//  MUSE_SOUNDS_EXPLORER
//
//  Created by Jeff Hagelberg on 2/1/24.
//

#ifndef MidiViewerComponent_h
#define MidiViewerComponent_h

#include <JuceHeader.h>
#include "MuseSoundsEvent.h"
#include "MidiData.h"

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
    MidiViewerComponent * parent;
    void paintBackground(Graphics& g);
};


class MidiViewerComponent : public juce::Component, public juce::ScrollBar::Listener {
public:
    
    MidiViewerComponent();
    virtual ~MidiViewerComponent() override;
    
    void paint (Graphics&) override;
    
    /**
     * Callback to perform the layout for the component
     */
    void resized() override;
    
    //called when body horinzation scrollbar moves
    void scrollBarMoved (ScrollBar* scrollBarThatHasMoved, double newRangeStart);


private:
    friend class MidiViewerComponentBody;
    friend class MidiViewerComponentHeader;
    friend class MeasurePainter;
    friend class BodyMeasurePainter;
    friend class RulerMeasurePainter;
    
    
    struct ColorScheme {
    
        Colour rulerBottomLineColor;
        Colour rulerBackgroundColor;
        Colour measureNumberColor;
        Colour wholeBeatLineColur;
        Colour measureLineColour;
        Colour measureRowBackgroundColor;
        Colour measureRowAltBackgroundColour;
        Colour noteRectangleBorderColor;
        Colour pitchSeparatorLineColor;
    };

    juce::Viewport bodyVp;
    MidiViewerComponentHeader header;
    MidiViewerComponentBody body;
    inline std::shared_ptr<MuseSoundsEvent> createTimeSignatureEvent(unsigned long long time, int beatsPerMeasure, int subdivisionQuantifier);
    inline std::shared_ptr<MuseSoundsEvent> createTempoEvent(unsigned long long time, double tempo);
    inline std::shared_ptr<MuseSoundsEvent> createNoteEvent(unsigned long long time, uint8 noteNumber, int length, uint8 velo);

    inline unsigned int getRowHeightInPixels();
    inline unsigned int getSamplesPerPixel();
    inline int samplesToPixels(uint64_t samples);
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
    //time signature changes
    //rendering: process iterator of events from left to right
    //events include: note, time signature change, tempo change
    const ColorScheme & getCurrentColorScheme();
    static const ColorScheme DARK_SCHEME;
    static const ColorScheme LIGHT_SCHEME;
    static const ColorScheme getDarkColorScheme();
    static const ColorScheme getLightColorScheme();
};







#endif /* MidiViewerComponent_h */
