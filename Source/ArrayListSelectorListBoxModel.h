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

#ifndef ArrayListSelectorListBoxModel_h
#define ArrayListSelectorListBoxModel_h

#include <JuceHeader.h>
#include <algorithm>

//List box model for the two list boxes in the
//arrow list selector.
class ArrayListSelectorListBoxModel  : public ListBoxModel {
public:
    
    ArrayListSelectorListBoxModel() {
    }
    
    /**
     * Sets the list of items that can be displayed.  Only the items
     * whose indices have been selected will be shown.
     */
    void setAvailableItems(const StringArray &items) {
        this->availableItems = &items;
    }
    
    /**
     * Updates the model to show the entire set of items
     * in the availableItems array
     */
    void showAll() {
        for(int i = 0 ; i < availableItems->size(); i++) {
            addSelectedIndex(i);
        }
    }
    
    /**
     * Replaces the entire set of items being displayed using their
     * indies in the availableItems array.
     *
     * @param indices : Set of replacement indices
     */
    void hideAll() {
        selectedIndices.clear();
    }
    
    
    /**
     * Replaces the entire set of items being displayed using their
     * indies in the availableItems array.
     *
     * @param indices : Set of replacement indices
     */
    void setSelectedIndexes(std::set<int> indices) {
        selectedIndices.clear();
        for(int value : indices) {
            selectedIndices.push_back(value);
        }
        resortIndices();
    }
    
    /**
     * Adds an item to be displayed using its index in the availableItems array
     *
     * @param i : the index of the item in the items array
     */
    void addSelectedIndex(int i) {
        selectedIndices.push_back(i);
        resortIndices();
    }

    /**
     * Removes an item from the list of displayed items using the index
     * of the items in the items array
     *
     * @param i : the index of the item in the items array
     */
    void removeSelectedIndex(int i) {
        selectedIndices.erase(std::remove(selectedIndices.begin(), selectedIndices.end(), i), selectedIndices.end());
    }
   
    /**
     * Gets the list of availableItems array indices that are being displayed
     */
    const std::vector<int> getSelectedIndices() const {
        return selectedIndices;
    }
   
    /**
     * Gets the number of rows being displayed
     */
    int getNumRows() override {
        return (int)selectedIndices.size();
    }
    
    /**
     * Determines the availableItems array index that corresponds
     * to a given 0-based row number
     */
    int getIndex(unsigned long rowIndex) {
        return selectedIndices[rowIndex];
    }
    
    /**
     * Paints the list box item for the specified row
     */
    void paintListBoxItem (int rowIndex, Graphics& g, int width, int height, bool rowIsSelected) override {
        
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
        int idx = getIndex(rowIndex);
        String labelText = availableItems->getReference(idx);
        
        //Paint the row text
        g.drawText (labelText,
                    5, 0, width, height,
                    Justification::centredLeft, true);
    }


private:
    
    //The indices of the items that should be displayed in the list box.  These
    //are sorted by ascending index
    std::vector<int> selectedIndices;
    
    //Array of all available items that can be selected
    const StringArray *availableItems;
    static bool compareFunction (int i,int j) { return (i<j); }

    /**
     * Sorts the selectedIndices array by ascending index
     */
    void resortIndices() {
        std::sort (selectedIndices.begin(), selectedIndices.end(), compareFunction);
    }
};


#endif /* ArrayListSelectorListBoxModel_h */
