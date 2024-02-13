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
/*
 * Ruler:
 
 *   +------+----------------+----------------+
 *   |      |1               |2               |
 *   |      |   |   |   |    |    |   |   |   |
 *   +------+----+---+---+---+----+---+---+---+
*    |      |    |   |   |   |    |   |   |   |

 *  - thicker lines on beat
 */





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

    inline unsigned int getRowHeightInPixels();
    inline unsigned int getSamplesPerPixel();

    //the will be configurable in some way (probably as a scale factor)
    unsigned int m_rowHeight = 20;
    unsigned int m_measureWidth = 20;
    
    const unsigned int rulerHeight = 20;
    const unsigned int subBeatTickHeight = 10;
    double m_sampleRate;
    const float DEFAULT_BEATS_PER_MINUTE = 80;
    const int DEFAULT_BEATS_PER_MEASURE = 4;
    MidiData midiData;
    std::shared_ptr<Viewport> m_containingViewPort;
    //time signature changes
    //rendering: process iterator of events from left to right
    //events include: note, time signature change, tempo change
    
};





#endif /* MidiViewerComponent_h */
