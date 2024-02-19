//
//  UtilitiesTest.cpp
//  MUSE_SOUNDS_EXPLORER
//
//  Created by Jeff Hagelberg on 1/16/24.
//

#include <stdio.h>

#include "../utils/Utilities.h"
class UtilitiesTest  : public juce::UnitTest
{
public:
    UtilitiesTest()  : juce::UnitTest ("Tests for Utilities") {}
    
    void runTest() override {
        beginTest("testFindInEmptyVector");
        testFindInEmptyVector();

        beginTest("testFindInOneElementVector");
        testFindInOneElementVector();
        
        beginTest("testFindInTwoElementVector");
        testFindInTwoElementVector();
        
        beginTest("testFindInThreeElementVector");
        testFindInTwoElementVector();
        
        beginTest("testFindInEvenSizedVector");
        testFindInEvenSizedVector();
        
        beginTest("testFindInOddSizedVector");
        testFindInOddSizedVector();
    }
    
    void testFindInEmptyVector() {
        std::vector<int> vector;
        bool found = mse::isPresentInSortedVector(vector, 5);
        expect(!found);
    }
    
    void testFindInOneElementVector() {
        std::vector<int> vector = {1};
        expect(!mse::isPresentInSortedVector(vector, 0));
        expect(!mse::isPresentInSortedVector(vector, 5));
        testAllElementsRecordedAsPresent(vector);
    }
    
    void testFindInTwoElementVector() {
        std::vector<int> vector = {1, 3};
        expect(!mse::isPresentInSortedVector(vector, 0));
        expect(!mse::isPresentInSortedVector(vector, 2));
        expect(!mse::isPresentInSortedVector(vector, 4));
        testAllElementsRecordedAsPresent(vector);

        
        std::vector<int> vector2 = {1, 2};
        expect(!mse::isPresentInSortedVector(vector2, 0));
        expect(!mse::isPresentInSortedVector(vector2, 3));
        testAllElementsRecordedAsPresent(vector2);
    }
    
    void testFindInThreeElementVector() {
        std::vector<int> vector = {1, 3, 5};
        expect(!mse::isPresentInSortedVector(vector, 0));
        expect(!mse::isPresentInSortedVector(vector, 2));
        expect(!mse::isPresentInSortedVector(vector, 4));
        expect(!mse::isPresentInSortedVector(vector, 6));
        testAllElementsRecordedAsPresent(vector);
        
        std::vector<int> vector2 = {1, 2, 3};
        expect(!mse::isPresentInSortedVector(vector2, 0));
        expect(!mse::isPresentInSortedVector(vector2, 4));
        testAllElementsRecordedAsPresent(vector2);

        
    }
    
    void testFindInEvenSizedVector() {
        std::vector<int> vector = {1, 3, 5, 33, 500, 512, 1024};
        expect(!mse::isPresentInSortedVector(vector, 1000));
        expect(!mse::isPresentInSortedVector(vector, 505));
        expect(!mse::isPresentInSortedVector(vector, 2));
        expect(!mse::isPresentInSortedVector(vector, 10000));
        expect(!mse::isPresentInSortedVector(vector, -10000));
        expect(!mse::isPresentInSortedVector(vector, 100));
        testAllElementsRecordedAsPresent(vector);
    }
    
    void testFindInOddSizedVector() {
        std::vector<int> vector = {1, 3, 5, 33, 500, 512, 1024, 100534};
        expect(!mse::isPresentInSortedVector(vector, 1000));
        expect(!mse::isPresentInSortedVector(vector, 505));
        expect(!mse::isPresentInSortedVector(vector, 2));
        expect(!mse::isPresentInSortedVector(vector, 10000));
        expect(!mse::isPresentInSortedVector(vector, 50000));
        expect(!mse::isPresentInSortedVector(vector, -10000));
        expect(!mse::isPresentInSortedVector(vector, 100));
        testAllElementsRecordedAsPresent(vector);
    }
    
    void testAllElementsRecordedAsPresent(std::vector<int> &vector) {
        for(int i : vector) {
            expect(mse::isPresentInSortedVector(vector, i));
        }
    }
};
 
// Creating a static instance will automatically add the instance to the array
// returned by UnitTest::getAllTests(), so the test will be included when you call
// UnitTestRunner::runAllTests()
static UtilitiesTest test;
