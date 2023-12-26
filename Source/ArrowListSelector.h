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
#include "DemoUtilities.h"
class ArrowListSelector final : public Component {
    
public:
    ArrowListSelector(const String& selectedLabel, const String &unselectedLabel, StringArray &items);
    const std::vector<int> getSelectedIndexes() const;
    void paint (Graphics& g) override;
    void resized() override;
    
    /** You can assign a lambda to this callback object to have it called when the selected items are changed. */
    std::function<void()> onChange;
    
private:
    ListBox selectedListBox;
    ListBox unselectedListBox;
    ArrayListSelectorListBoxModel selectedListModel;
    ArrayListSelectorListBoxModel unselectedListModel;
    TextButton selectButton;
    TextButton unselectButton;
    Label selectedItemsLabel;
    Label availableItemsLabel;

    std::vector<int> convertToArticulationIndices(std::vector<int> list, ArrayListSelectorListBoxModel &model);
    std::vector<int> getSelectedIndices(SparseSet<int> &set);
    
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
