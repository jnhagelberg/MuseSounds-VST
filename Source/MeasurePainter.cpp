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
    m_colorScheme(parent->getCurrentColorScheme()) {
        
}

void MeasurePainter::paintMeasures(Graphics &g) {
    //draw background
    
    std::shared_ptr<BeatIterator> beatIt = m_parent->midiData.getBeatIterator(m_parent->DEFAULT_PLAYBACK_INFO);
    int measureNumber = 0;
    uint64_t lastSampleNumber = m_parent->midiData.getLastEventTimestamp();

    while(beatIt->getSampleNumber() <= lastSampleNumber) {
        uint64_t curSampleNumber = beatIt->getSampleNumber();
        int pixelForSample = curSampleNumber / m_parent->getSamplesPerPixel();
        int curMeasureNumber = beatIt->getMeasureNumber();
        double beat = beatIt->getElapsedBeatsInMeasure();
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


/**
 
 
 unsigned int rulerY = getHeight();
 g.setColour(scheme.measureRowBackgroundColor);
 g.fillRect(0, rulerY, getWidth(), getHeight());

 float rulerLineThickness = 0.3f;
 float measureBarThickness = 2.0f;
 float wholeBeatThickness = 1.0f;

 g.setColour(scheme.rulerBottomLineColor);
 g.drawLine(0, rulerY, getWidth(), rulerY);

 float beatRulerHeightPct = .25f;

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
         g.drawLine(pixelForSample, (1 - beatRulerHeightPct) * getHeight(), pixelForSample, getHeight(), wholeBeatThickness);
     }
     beatIt->advanceUsingBeats(.25);
 }        
 */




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

