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
class ArrayListSelectorListBoxModel  : public ListBoxModel {
public:
    
    ArrayListSelectorListBoxModel() {
    }
    
    void setLabels(const StringArray &items) {
        this->items = &items;
    }
    
    void selectAll() {
        for(int i = 0 ; i < items->size(); i++) {
            addSelectedIndex(i);
        }
    }
    
    void unselectAll() {
        selectedIndices.clear();
    }
    
    void setSelectedIndexes(std::set<int> indices) {
        selectedIndices.clear();
        for(int value : indices) {
            selectedIndices.push_back(value);
        }
        resortIndices();
    }
    
    void addSelectedIndex(int i) {
        selectedIndices.push_back(i);
        resortIndices();
    }


    
    void removeSelectedIndex(int i) {
        selectedIndices.erase(std::remove(selectedIndices.begin(), selectedIndices.end(), i), selectedIndices.end());
    }
   
    const std::vector<int> getSelectedIndices() const {
        return selectedIndices;
    }
   
    int getNumRows() override {
        return (int)selectedIndices.size();
    }
    
    int getIndex(int rowNumber) {
        return selectedIndices[rowNumber];
    }
    
    void paintListBoxItem (int rowNumber, Graphics& g, int width, int height, bool rowIsSelected) override {
        if (rowNumber >= getNumRows()) {
            g.fillAll (Colours::white);
            return;
        }
            if (rowIsSelected) {
                g.fillAll (Colours::lightblue);
            }
            g.setColour (LookAndFeel::getDefaultLookAndFeel().findColour (Label::textColourId));
            g.setFont ((float) height * 0.7f);
           int idx = getIndex(rowNumber);
            String labelText = items->getReference(idx);
            g.drawText (labelText,
                        5, 0, width, height,
                        Justification::centredLeft, true);
    }


private:
    std::vector<int> selectedIndices;
    const StringArray *items;
    static bool compareFunction (int i,int j) { return (i<j); }

    void resortIndices() {
        std::sort (selectedIndices.begin(), selectedIndices.end(), compareFunction);
    }
};


#endif /* ArrayListSelectorListBoxModel_h */
