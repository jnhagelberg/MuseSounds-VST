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
    
    ArrayListSelectorListBoxModel();
    
    /**
     * Sets the list of items that can be displayed.  Only the items
     * whose indices have been selected will be shown.
     */
    void setAvailableItems(const StringArray &items);
    
    /**
     * Updates the model to show the entire set of items
     * in the availableItems array
     */
    void showAll();
    
    /**
     * Replaces the entire set of items being displayed using their
     * indies in the availableItems array.
     *
     * @param indices : Set of replacement indices
     */
    void hideAll();
    
    bool isSelected(unsigned int index) const;
    /**
     * Replaces the entire set of items being displayed using their
     * indies in the availableItems array.
     *
     * @param indices : Set of replacement indices
     */
    void setSelectedIndexes(std::set<unsigned int> indices);
    
    /**
     * Adds an item to be displayed using its index in the availableItems array
     *
     * @param i : the index of the item in the items array
     */
    void addSelectedIndex(unsigned int i);

    /**
     * Removes an item from the list of displayed items using the index
     * of the items in the items array
     *
     * @param i : the index of the item in the items array
     */
    void removeSelectedIndex(unsigned int i);
    /**
     * Gets the list of availableItems array indices that are being displayed
     */
    const std::vector<unsigned int> getSelectedIndices() const;
   
    /**
     * Gets the number of rows being displayed
     */
    int getNumRows() override;
    
    /**
     * Determines the availableItems array index that corresponds
     * to a given 0-based row number
     */
    unsigned int getIndex(unsigned int rowIndex) const;
    
    /**
     * Paints the list box item for the specified row
     */
    void paintListBoxItem (int rowIndex, Graphics& g, int width, int height, bool rowIsSelected) override;
    
private:
    
    //The indices of the items that should be displayed in the list box.  These
    //are sorted by ascending index
    std::vector<unsigned int> selectedIndices;
    
    //Array of all available items that can be selected
    const StringArray *availableItems;

    /**
     * Sorts the selectedIndices array by ascending index
     */
    inline void resortIndices();
};


#endif /* ArrayListSelectorListBoxModel_h */
