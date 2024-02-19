//
//  ScrollbarLinkedComponent.hpp
//  MUSE_SOUNDS_EXPLORER
//
//  Created by Jeff Hagelberg on 2/18/24.
//

#ifndef ScrollbarLinkedComponent_h
#define ScrollbarLinkedComponent_h

#include <stdio.h>
#include <JuceHeader.h>

class ScrollbarLinkedComponent : public juce::Component,  public juce::ScrollBar::Listener {
public:
    ScrollbarLinkedComponent(Viewport & linkedVp, bool linkHoriz, bool linkVert);
    void setScrolledComponent(juce::Component * component);
    void scrollBarMoved (ScrollBar* scrollBarThatHasMoved, double newRangeStart) override;
private:
    juce::Component * scrolledComponent;
    juce::ScrollBar * linkedHScrollbar;
    juce::ScrollBar * linkedVScrollbar;
};

#endif /* ScrollbarLinkedComponent_h */
