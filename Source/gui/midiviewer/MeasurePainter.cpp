//
//  MeasurePainter.cpp
//  MUSE_SOUNDS_EXPLORER
//
//  Created by Jeff Hagelberg on 2/17/24.
//

#include "MeasurePainter.h"

MeasurePainter::MeasurePainter(Component *component, MidiViewerComponent *parent) :
    m_parent(parent),
    m_component(component),
    m_colorScheme(ColorSchemes::getCurrentColorScheme()) {
        
}

void MeasurePainter::paintMeasures(Graphics &g) {
    //draw background
    
    std::shared_ptr<BeatIterator> beatIt = m_parent->midiData.getBeatIterator(m_parent->DEFAULT_PLAYBACK_INFO);
    int measureNumber = 0;
    uint64_t lastSampleNumber = m_parent->midiData.getLastEventTimestamp();

    while(beatIt->getSampleNumber() <= lastSampleNumber) {
        uint64_t curSampleNumber = beatIt->getSampleNumber();
        int pixelForSample = m_parent->samplesToPixels(curSampleNumber);
        int curMeasureNumber = beatIt->getMeasureNumber();
        double beat = beatIt->getElapsedBeatsInMeasure();
        //double beat = beatIt->getElapsedQuarterNotesInMeasure();
        bool isWholeBeat = std::abs(beat - static_cast<int>(beat)) < .00001;
        if (curMeasureNumber != measureNumber) {
            onMeasureStart(g, pixelForSample, curMeasureNumber);
            measureNumber = curMeasureNumber;
        }
        else if(isWholeBeat) {
            onWholeBeatStart(g, pixelForSample);
        }
        beatIt->advanceUsingBeats(0.25);
        //beatIt->advanceUsingQuarterNotes(1.0);
    }
}

BodyMeasurePainter::BodyMeasurePainter(Component *component, MidiViewerComponent *parent) :
MeasurePainter(component, parent) {
        
}
void BodyMeasurePainter::onMeasureStart(Graphics &g, int pixel, int /* measureNumber */)  {
    g.setColour(m_colorScheme.measureLineColour);
    //we are at the start of a new measure.  Draw thick vertical line
    g.drawLine(pixel, 0, pixel, m_component->getHeight(), measureBarThickness);
}

void BodyMeasurePainter::onWholeBeatStart(Graphics &g, int pixel)  {
    g.setColour(m_colorScheme.wholeBeatLineColur);
    g.drawLine(pixel, 0, pixel, m_component->getHeight(), wholeBeatThickness);
}


RulerMeasurePainter::RulerMeasurePainter(Component *component, MidiViewerComponent *parent) :
MeasurePainter(component, parent) {
        
}


void RulerMeasurePainter::onMeasureStart(Graphics &g, int pixel, int measureNumber )  {
    //we are at the start of a new measure.  Draw thick vertical line
    Font f;
    g.setFont(f);

    //draw measure number
    String measureNumString = String(measureNumber);
    int textWidth = f.getStringWidth(measureNumString) + 2;
    int textX = pixel + 3;
    //only draw measure number if it does not overlap with the previous one
    if (textX > endOfLastMeasureLabelX) {
        g.setColour(m_colorScheme.measureLineColour);
        g.drawLine(pixel, 0, pixel, m_component->getHeight(), measureBarThickness);
        g.setColour(m_colorScheme.measureNumberColor);
        g.drawText(measureNumString, textX, 0, textWidth, m_component->getHeight(), Justification::left);
        endOfLastMeasureLabelX = textX + textWidth;
    }
}

void RulerMeasurePainter::onWholeBeatStart(Graphics &g, int pixel)  {
    g.setColour(m_colorScheme.wholeBeatLineColur);
    g.drawLine(pixel, (1 - beatRulerHeightPct) * m_component->getHeight(), pixel, m_component->getHeight(), wholeBeatThickness);
}

