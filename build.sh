#!/bin/sh

#Check if JUCE has been downloaded and installed
if [ ! -d JUCE ]; then
   git clone https://github.com/juce-framework/JUCE
fi

#Generate build files - debug mode
cmake -B cmake-build

#generate build files  - release mode
#cmake -DCMAKE_BUILD_TYPE=Release -B cmake-build

#Perform build 
#cmake --build cmake-build --target MuseSoundsPlugin_VST3
cmake --build cmake-build


#Validation
auval -v aumu Muse JefH
#--target MuseSoundsPlugin

#  cmake --build build (--target targetNameFromCMakeLists) (--config Release/Debug/...)

#generate x-code project
#cmake -B xcode-build -GXcode

