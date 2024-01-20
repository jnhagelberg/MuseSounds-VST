#!/bin/sh

#Check if JUCE has been downloaded and installed
if [ ! -d JUCE ]; then
   git clone https://github.com/juce-framework/JUCE
fi

#Generate build files
cmake -B cmake-build

#Perform build
cmake --build cmake-build   

#  cmake --build build (--target targetNameFromCMakeLists) (--config Release/Debug/...)

#generate x-code project
#cmake -B xcode-build -GXcode

#generate release x-code project
#cmake -DCMAKE_BUILD_TYPE=Release -B xcode-build -GXcode
