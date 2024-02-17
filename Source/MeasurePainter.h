//
//  MeasurePainter.hpp
//  MUSE_SOUNDS_EXPLORER
//
//  Created by Jeff Hagelberg on 2/17/24.
//

#ifndef MeasurePainter_h
#define MeasurePainter_h

#include <stdio.h>
#include <JuceHeader.h>
#include "MidiViewerComponent.h"

class MeasurePainter {
public:
    MeasurePainter(Component *component, MidiViewerComponent *parent);
    void paintMeasures(Graphics &g);

protected:
    
    virtual void onMeasureStart(Graphics &g, int pixel, int measureNumber) = 0;
    virtual void onWholeBeatStart(Graphics &g, int pixel) = 0;
    static constexpr float rulerLineThickness = 0.3f;
    static constexpr float measureBarThickness = 2.0f;
    static constexpr float wholeBeatThickness = 1.0f;
    MidiViewerComponent * m_parent;
    Component * m_component;
    MidiViewerComponent::ColorScheme m_colorScheme;
};

class RulerMeasurePainter : public MeasurePainter {
public:
    RulerMeasurePainter(Component *component, MidiViewerComponent *parent);
    void onMeasureStart(Graphics &g, int pixel, int measureNumber) override;
    void onWholeBeatStart(Graphics &g, int pixel) override;
private:
    int endOfLastMeasureLabelX = 0;
    static constexpr float beatRulerHeightPct = .25f;
};

class BodyMeasurePainter : public MeasurePainter {
public:
    BodyMeasurePainter(Component *component, MidiViewerComponent *parent);
    void onMeasureStart(Graphics &g, int pixel, int measureNumber) override;
    void onWholeBeatStart(Graphics &g, int pixel) override;
};

#endif /* MeasurePainter_h */
