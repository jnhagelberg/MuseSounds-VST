#include <JuceHeader.h>

int main (int argc, char* argv[])
{

    // Your code goes here!
    juce::ignoreUnused (argc, argv);

    juce::UnitTestRunner runner;
    runner.runAllTests();
    int nResults = runner.getNumResults();
    int nFailures = 0;
    int nSuccesses = 0;
    for(int i = 0; i < nResults; i++) {
        const juce::UnitTestRunner::TestResult * result = runner.getResult(i);
        if (result->failures != 0) {
            nFailures++;
        }
        else {
            nSuccesses++;
        }
    }
    std::cout << "\n";
    std::cout << "======================================================\n";
    std::cout << "Ran " << nResults << " Test(s).  Passing Tests: " << nSuccesses << ".  Failing Tests: " << nFailures << ".\n";
    std::cout << "======================================================\n";

    if (nFailures > 0) {
        return 1;
    }
    return 0;
}
