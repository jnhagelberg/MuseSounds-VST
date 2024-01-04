#!/bin/sh

#Check if JUCE has been downloaded and installed
if [ ! -d JUCE ]; then
   git clone https://github.com/juce-framework/JUCE
fi

#Generate build files
cmake -B cmake-build

#Perform build
cmake --build cmake-build   

#generate x-code project
#cmake -B xcode-build -GXcode
