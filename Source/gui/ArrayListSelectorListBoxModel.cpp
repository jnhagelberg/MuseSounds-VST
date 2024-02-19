//
//  ArrayListSelectorListBoxModel.cpp
//  MuseSoundsExplorer
//
//  Created by Jeff Hagelberg on 1/16/24.
//

#include "ArrayListSelectorListBoxModel.h"
#include "../utils/Utilities.h"

ArrayListSelectorListBoxModel::ArrayListSelectorListBoxModel() {
}

/**
 * Sets the list of items that can be displayed.  Only the items
 * whose indices have been selected will be shown.
 */
void ArrayListSelectorListBoxModel::setAvailableItems(const StringArray &items) {
    this->availableItems = &items;
}

/**
 * Updates the model to show the entire set of items
 * in the availableItems array
 */
void ArrayListSelectorListBoxModel::showAll() {
    for(unsigned int i = 0 ; i < (unsigned int)availableItems->size(); i++) {
        addSelectedIndex(i);
    }
}

/**
 * Replaces the entire set of items being displayed using their
 * indies in the availableItems array.
 *
 * @param indices : Set of replacement indices
 */
void ArrayListSelectorListBoxModel::hideAll() {
    selectedIndices.clear();
}

bool ArrayListSelectorListBoxModel::isSelected(unsigned int index) const {
    return mse::isPresentInSortedVector(selectedIndices, index);
}

/**
 * Replaces the entire set of items being displayed using their
 * indies in the availableItems array.
 *
 * @param indices : Set of replacement indices
 */
void ArrayListSelectorListBoxModel::setSelectedIndexes(std::set<unsigned int> indices) {
    selectedIndices.clear();
    for(unsigned int value : indices) {
        selectedIndices.push_back(value);
    }
    resortIndices();
}

/**
 * Adds an item to be displayed using its index in the availableItems array
 *
 * @param i : the index of the item in the items array
 */
void ArrayListSelectorListBoxModel::addSelectedIndex(unsigned int i) {
    selectedIndices.push_back(i);
    resortIndices();
}

/**
 * Removes an item from the list of displayed items using the index
 * of the items in the items array
 *
 * @param i : the index of the item in the items array
 */
void ArrayListSelectorListBoxModel::removeSelectedIndex(unsigned int i) {
    selectedIndices.erase(std::remove(selectedIndices.begin(), selectedIndices.end(), i), selectedIndices.end());
}

/**
 * Gets the list of availableItems array indices that are being displayed
 */
const std::vector<unsigned int> ArrayListSelectorListBoxModel::getSelectedIndices() const {
    return selectedIndices;
}

/**
 * Gets the number of rows being displayed
 */
int ArrayListSelectorListBoxModel::getNumRows() {
    return (int)selectedIndices.size();
}

/**
 * Determines the availableItems array index that corresponds
 * to a given 0-based row number
 */
unsigned int ArrayListSelectorListBoxModel::getIndex(unsigned int rowIndex) const {
    return selectedIndices[rowIndex];
}

/**
 * Paints the list box item for the specified row
 */
void ArrayListSelectorListBoxModel::paintListBoxItem (int rowIndex, Graphics& g, int width, int height, bool rowIsSelected) {
    
    //if the row index is invalid, just paint a white row
    if (rowIndex >= getNumRows()) {
        g.fillAll (Colours::white);
        return;
    }
    
    //If the row has been selected, paing a light-blue background
    if (rowIsSelected) {
        g.fillAll (Colours::lightblue);
    }
    
    
    g.setColour (LookAndFeel::getDefaultLookAndFeel().findColour (Label::textColourId));
    g.setFont ((float) height * 0.7f);
    
    //Determine the label text for the row
    unsigned int idx = getIndex((unsigned int)rowIndex);
    String labelText = availableItems->getReference((int)idx);
    
    //Paint the row text
    g.drawText (labelText,
                5, 0, width, height,
                Justification::centredLeft, true);
}

/**
 * Sorts the selectedIndices array by ascending index
 */
inline void ArrayListSelectorListBoxModel::resortIndices() {

    std::sort (selectedIndices.begin(), selectedIndices.end(), [](int i, int j)
               {
                   return i < j;
    });
}
