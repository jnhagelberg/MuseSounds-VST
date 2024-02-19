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

#ifndef ArrowListSelector_h
#define ArrowListSelector_h

#include <stdio.h>
#include <JuceHeader.h>
#include "ArrayListSelectorListBoxModel.h"
#include "../utils/Utilities.h"

/**
 * Reusable graphic Compoent that allows you to select multiple values from
 * a list by moving them from an "available items" list to a "selected items" list
 * by clicking arrow buttons.  The compoent is shown as two side-by-side
 * list boxes  with left/right arrow buttons between them.
 *
 */
class ArrowListSelector final : public Component {
    
public:
    ArrowListSelector(const String& selectedLabel, const String &unselectedLabel, const StringArray &items);
    const std::vector<unsigned int> getSelectedIndexes() const;
    bool isSelected(unsigned int index) const;
    void setSelected(unsigned int index, bool selected);
    void paint (Graphics& g) override;
    void resized() override;
    
    /** You can assign a lambda to this callback object to have it called when the selected items are changed. */
    std::function<void()> onChange;
    
private:
    ListBox selectedItemsListBox;
    ListBox availableItemsListBox;
    ArrayListSelectorListBoxModel selectedItemsListModel;
    ArrayListSelectorListBoxModel availableItemsListModel;
    TextButton selectButton;
    TextButton unselectButton;
    Label selectedItemsLabel;
    Label availableItemsLabel;

    std::vector<unsigned int> convertRowIndicesToItemListIndices(std::vector<unsigned int> list, ArrayListSelectorListBoxModel &model);
    std::vector<unsigned int> getAllItems(SparseSet<int> &set);
    
    void performItemSelect();
    void resetListBoxes();
    void performItemDeselect();
    
    /**
     *  Returns a set containing the numbers in [0, count) that are not in the specified set
     */
    static std::unordered_set<int> invert(std::unordered_set<int> &toInvert, int count) {
        std::unordered_set<int> result;
        for(int i = 0; i < count; i++) {
            if (toInvert.find(i) == toInvert.cend()) {
                result.insert(i);
            }
        }
        return result;
    }
};

#endif /* ArrowListSelector_h */
