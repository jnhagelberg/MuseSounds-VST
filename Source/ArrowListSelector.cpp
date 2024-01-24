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

ArrowListSelector::ArrowListSelector(const String& selectedLabel, const String &unselectedLabel, const StringArray &items) {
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
    
    //Set up available/selected list box models.  The two models
    //share the same list of items.  The available model starts with
    //the entire set of items, and the selected model starts out
    //empty.
    selectedItemsListModel.setAvailableItems(items);
    availableItemsListModel.setAvailableItems(items);
    selectedItemsListModel.hideAll();
    availableItemsListModel.showAll();
    
    
    //Set up and display the selected/available items
    //list boxes
    selectedItemsListBox.setMultipleSelectionEnabled (true);
    availableItemsListBox.setMultipleSelectionEnabled (true);
    selectedItemsListBox.setModel(&selectedItemsListModel);
    availableItemsListBox.setModel(&availableItemsListModel);
    addAndMakeVisible(selectedItemsListBox);
    addAndMakeVisible(availableItemsListBox);
}

/**
 * Gets the list of indices in the items array that have been selected.
 */
const std::vector<unsigned int> ArrowListSelector::getSelectedIndexes() const {
    return selectedItemsListModel.getSelectedIndices();
}

bool ArrowListSelector::isSelected(unsigned int index) const {
    return selectedItemsListModel.isSelected(index);
}

void ArrowListSelector::setSelected(unsigned int index, bool selected) {
    bool currentlySelected = isSelected(index);
    if (currentlySelected == selected) {
        return;
    }
    
    if (selected) {
        selectedItemsListModel.addSelectedIndex(index);
        availableItemsListModel.removeSelectedIndex(index);
    }
    else {
        selectedItemsListModel.removeSelectedIndex(index);
        availableItemsListModel.addSelectedIndex(index);
    }
    
    //Update the content to force the row count to be recomputed
    selectedItemsListBox.updateContent();
    availableItemsListBox.updateContent();
}

/**
 * Paints the background of the component
 */
void ArrowListSelector::paint (Graphics& g) {
    g.fillAll (mse::getUIColourIfAvailable (LookAndFeel_V4::ColourScheme::UIColour::windowBackground));
}

void ArrowListSelector::resized() {
    
    //keep the button size, label size, and space between the list boxes
    //fixed.  Compute the list box size/position to fill up all of the
    //remaining space
    int labelWidth = 200;
    int headerLabelHeight = 16;
    int buttonSideSpace = 20;
    int buttonWidth = 50;
    int buttonHeight = 20;
    int vertSpaceBetweenLabelAndListBox = 10;
    int vertSpaceBetweenButtons = 20;
    int horizSpaceBetweenListBoxes = buttonWidth + buttonSideSpace*2;
    int listBoxWidth = (getWidth() -  horizSpaceBetweenListBoxes) / 2;
    int listBoxHeight = getHeight() - headerLabelHeight - vertSpaceBetweenLabelAndListBox;
    
    int availableListBoxX = 0;
    int selectedListBoxX = listBoxWidth + horizSpaceBetweenListBoxes;
    
    availableItemsLabel.setBounds(availableListBoxX, 0, labelWidth, headerLabelHeight);
    selectedItemsLabel.setBounds(selectedListBoxX, 0, labelWidth, headerLabelHeight);

    int listBoxY = headerLabelHeight + vertSpaceBetweenLabelAndListBox;
    availableItemsListBox.setBounds(availableListBoxX, listBoxY, listBoxWidth, listBoxHeight);
    selectedItemsListBox.setBounds(selectedListBoxX, listBoxY, listBoxWidth, listBoxHeight);
    
    int buttonsHeight = buttonHeight * 2 + vertSpaceBetweenButtons;
    
    int buttonX = listBoxWidth + buttonSideSpace;

    int topButtonY = listBoxY + (listBoxHeight - buttonsHeight) / 2;
    
    selectButton.setBounds(buttonX, topButtonY, buttonWidth, buttonHeight);
    unselectButton.setBounds(buttonX, topButtonY + buttonHeight + vertSpaceBetweenButtons, buttonWidth, buttonHeight);

}

/**
 * Converts a list of seleted row indixes to the list of corresponding indixes
 * in the list of items available to be seleted
 */
std::vector<unsigned int> ArrowListSelector::convertRowIndicesToItemListIndices(std::vector<unsigned int> list, ArrayListSelectorListBoxModel &model) {
    std::vector<unsigned int> result;
    for(unsigned int x : list) {
        result.push_back(model.getIndex(x));
    }
    return result;
}

/**
 * Gets the entire set of items in a sparse set
 */
std::vector<unsigned int> ArrowListSelector::getAllItems(SparseSet<int> &set) {
    std::vector<unsigned int> result;
    const int nRanges = set.getNumRanges();
    for(int i = 0; i < nRanges; i++) {
        const Range<int> range = set.getRange(i);
        const unsigned int start = (unsigned int)range.getStart();
        const unsigned int end = (unsigned int)range.getEnd();
        for(unsigned int j = start; j < end; j++) {
            result.push_back(j);
        }
    }
    return result;
}

/**
 * Callback invoked when the "select" arrow button is chosen.  This moves
 * the items selected in the "available items" list box into the "selected items"
 * list box.  This is accomplished by updating the seleted index
 * lists in the two models.
 */
void ArrowListSelector::performItemSelect() {
    SparseSet<int> selectedRanges = availableItemsListBox.getSelectedRows();
    std::vector<unsigned int> indices = getAllItems(selectedRanges);
    //convert al; indxes up front since this process impacts the
    //indices of the items in the list boxes
    std::vector<unsigned int> convertedIndices = convertRowIndicesToItemListIndices(indices, availableItemsListModel);
    for(unsigned int index : convertedIndices) {
        selectedItemsListModel.addSelectedIndex(index);
        availableItemsListModel.removeSelectedIndex(index);
    }
    
    //update the list boxes to show the new content and clear their selections
    resetListBoxes();
    
    //invoke callback if there is one
    NullCheckedInvocation::invoke (onChange);
}

/**
 * Unselect everything in both listboxes and notify them that
 * their content was changed.
 */
void ArrowListSelector::resetListBoxes() {
    
    //Unselect everything
    availableItemsListBox.deselectAllRows();
    selectedItemsListBox.deselectAllRows();
    
    //Update the content to force the row count to be recomputed
    selectedItemsListBox.updateContent();
    availableItemsListBox.updateContent();
}

/**
 * Callback invokved when the "deselect" button is clicked.  This moves the items
 * seleted in the "selected items" listbox back into the "available items" listbox.
 * This is accomplished by updating the selected index lists in the two
 * models.
 */
void ArrowListSelector::performItemDeselect() {
    SparseSet<int> selectedRanges = selectedItemsListBox.getSelectedRows();
    std::vector<unsigned int> indices = getAllItems(selectedRanges);
    //convert all indexes up front since this process impacts the
    //indices of the items in the list boxes
    std::vector<unsigned int> convertedIndices = convertRowIndicesToItemListIndices(indices, selectedItemsListModel);
    for(unsigned int index : convertedIndices) {
        availableItemsListModel.addSelectedIndex(index);
        selectedItemsListModel.removeSelectedIndex(index);
    }
    //update the list boxes to show the new content and clear their selections
    resetListBoxes();
    
    //invoke the callback if there is one
    NullCheckedInvocation::invoke (onChange);
}
