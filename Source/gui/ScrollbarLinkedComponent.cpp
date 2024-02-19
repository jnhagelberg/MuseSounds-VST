//
//  ScrollbarLinkedComponent.cpp
//  MUSE_SOUNDS_EXPLORER
//
//  Created by Jeff Hagelberg on 2/18/24.
//

#include "ScrollbarLinkedComponent.h"

ScrollbarLinkedComponent::ScrollbarLinkedComponent(Viewport & linkedVp, bool linkHoriz, bool linkVert) {
    if (linkHoriz) {
        linkedHScrollbar = & linkedVp.getHorizontalScrollBar();
        linkedHScrollbar->addListener(this);
    }
    
    if (linkVert) {
        linkedVScrollbar = & linkedVp.getVerticalScrollBar();
        linkedVScrollbar->addListener(this);
    }
}

void ScrollbarLinkedComponent::setScrolledComponent(juce::Component * component) {
    this->scrolledComponent = component;
    addAndMakeVisible(component);
}

void ScrollbarLinkedComponent::scrollBarMoved (ScrollBar* scrollBarThatHasMoved, double newRangeStart)  {
    if (scrollBarThatHasMoved == linkedHScrollbar) {
        std::cout << "h scrolling to " << newRangeStart;
        int calculatedNewRangeStart = static_cast<int>(newRangeStart)*-1;
        scrolledComponent->setTopLeftPosition(calculatedNewRangeStart, 0);
    }
    if (scrollBarThatHasMoved == linkedVScrollbar) {
        std::cout << "v scrolling to " << newRangeStart;
        int calculatedNewRangeStart = static_cast<int>(newRangeStart) * -1;
        scrolledComponent->setTopLeftPosition(0, calculatedNewRangeStart);
    }
}
