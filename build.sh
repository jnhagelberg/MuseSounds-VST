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
#cmake --build cmake-build
#rm -rf /Users/jeff/Library/Audio/Plug-Ins/Components/MuseSounds.component
#rm -rf /Users/jeff/Library/Audio/Plug-Ins/VST3/MuseSounds.vst3
cmake --build cmake-build --target MuseSoundsPlugin_AU
code=$?
if [ $code -ne 0 ]; then
   echo "Build failed"
   exit;
fi


#Validation
auval -al
auval -v aumu Muse JefH
auval -v aumu Muse JefH
auval -v aumu Muse JefH


#  cmake --build build (--target targetNameFromCMakeLists) (--config Release/Debug/...)

#generate x-code project
#cmake -B xcode-build -GXcode

