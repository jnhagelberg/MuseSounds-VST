/*
 * Copyright (C) 2024 Jeffrey N. Hagelberg
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 3 as
 * published by the Free Software Foundation.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */
#include "ArrowListSelector.h"

ArrowListSelector::ArrowListSelector(const String& selectedLabel, const String &unselectedLabel, StringArray &items) {
    selectButton.setButtonText(juce::CharPointer_UTF8 ("\xe2\x86\x92"));
    unselectButton.setButtonText(juce::CharPointer_UTF8 ("\xe2\x86\x90"));
    
    selectButton.onClick = [this] {

        performItemSelect();
    };
    
    unselectButton.onClick = [this] {
        performItemDeselect();
    };
    
    addAndMakeVisible(selectButton);
    addAndMakeVisible(unselectButton);
    
    selectedItemsLabel.setText(selectedLabel, NotificationType::dontSendNotification);
    availableItemsLabel.setText(unselectedLabel, NotificationType::dontSendNotification);
    addAndMakeVisible(selectedItemsLabel);
    addAndMakeVisible(availableItemsLabel);
    
    selectedListModel.setLabels(items);
    unselectedListModel.setLabels(items);
    selectedListBox.setMultipleSelectionEnabled (true);
    unselectedListBox.setMultipleSelectionEnabled (true);
    selectedListModel.unselectAll();
    unselectedListModel.selectAll();
    selectedListBox.setModel(&selectedListModel);
    unselectedListBox.setModel(&unselectedListModel);
    addAndMakeVisible(selectedListBox);
    addAndMakeVisible(unselectedListBox);
}

const std::vector<int> ArrowListSelector::getSelectedIndexes() const {
    return selectedListModel.getSelectedIndices();
}

void ArrowListSelector::paint (Graphics& g) {
    g.fillAll (getUIColourIfAvailable (LookAndFeel_V4::ColourScheme::UIColour::windowBackground));
}

void ArrowListSelector::resized() {
    
    int border = 0;
    int labelWidth = 200;
    int headerLabelHeight = 16;
    int buttonSideSpace = 20;
    int buttonWidth = 50;
    int buttonHeight = 20;
    int spacerHeight = 10;
    int vertSpaceBetweenButtons = 20;
    int spaceBetween = buttonWidth + buttonSideSpace*2;
    int listBoxWidth = (getWidth() -  2*border - spaceBetween) / 2;
    int listBoxHeight = getHeight() - 2*border - headerLabelHeight - spacerHeight;
    
    int unseletedBoxX = border;
    int selectedBoxX = border + listBoxWidth + spaceBetween;
    
    availableItemsLabel.setBounds(unseletedBoxX, border, labelWidth, headerLabelHeight);
    selectedItemsLabel.setBounds(selectedBoxX, border, labelWidth, headerLabelHeight);

    int listBoxY = border + headerLabelHeight + spacerHeight;
    unselectedListBox.setBounds(unseletedBoxX, listBoxY, listBoxWidth, listBoxHeight);
    selectedListBox.setBounds(selectedBoxX, listBoxY, listBoxWidth, listBoxHeight);
    
    int buttonsHeight = buttonHeight * 2 + vertSpaceBetweenButtons;
    
    int buttonX = border + listBoxWidth + buttonSideSpace;

    int topButtonY = listBoxY + (listBoxHeight - buttonsHeight) / 2;
    
    selectButton.setBounds(buttonX, topButtonY, buttonWidth, buttonHeight);
    unselectButton.setBounds(buttonX, topButtonY + buttonHeight + vertSpaceBetweenButtons, buttonWidth, buttonHeight);

}

std::vector<int> ArrowListSelector::convertToArticulationIndices(std::vector<int> list, ArrayListSelectorListBoxModel &model) {
    std::vector<int> result;
    for(int x : list) {
        result.push_back(model.getIndex(x));
    }
    return result;
}

std::vector<int> ArrowListSelector::getSelectedIndices(SparseSet<int> &set) {
    std::vector<int> result;
    const int nRanges = set.getNumRanges();
    for(int i = 0; i < nRanges; i++) {
        const Range<int> range = set.getRange(i);
        const int start = range.getStart();
        const int end = range.getEnd();
        for(int j = start; j < end; j++) {
            result.push_back(j);
        }
    }
    return result;
}

void ArrowListSelector::performItemSelect() {
    SparseSet<int> selectedRanges = unselectedListBox.getSelectedRows();
    std::vector<int> indices = getSelectedIndices(selectedRanges);
    //convert al indxes up front since this process impacts the
    //indices
    std::vector<int> convertedIndices = convertToArticulationIndices(indices, unselectedListModel);
    for(int index : convertedIndices) {
        selectedListModel.addSelectedIndex(index);
        unselectedListModel.removeSelectedIndex(index);
    }
    resetListBoxes();
    NullCheckedInvocation::invoke (onChange);
}

void ArrowListSelector::resetListBoxes() {
    unselectedListBox.deselectAllRows();
    selectedListBox.deselectAllRows();
    selectedListBox.updateContent();
    unselectedListBox.updateContent();
}


void ArrowListSelector::performItemDeselect() {
    SparseSet<int> selectedRanges = selectedListBox.getSelectedRows();
    std::vector<int> indices = getSelectedIndices(selectedRanges);
    //convert al indxes up front since this process impacts the
    //indices
    std::vector<int> convertedIndices = convertToArticulationIndices(indices, selectedListModel);
    for(int index : convertedIndices) {
        unselectedListModel.addSelectedIndex(index);
        selectedListModel.removeSelectedIndex(index);
    }
    resetListBoxes();
    NullCheckedInvocation::invoke (onChange);
}
