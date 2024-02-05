/*
  ==============================================================================

   This file is part of the JUCE examples.
   Copyright (c) 2022 - Raw Material Software Limited

   The code included in this file is provided under the terms of the ISC license
   http://www.isc.org/downloads/software-support-policy/isc-license. Permission
   To use, copy, modify, and/or distribute this software for any purpose with or
   without fee is hereby granted provided that the above copyright notice and
   this permission notice appear in all copies.

   THE SOFTWARE IS PROVIDED "AS IS" WITHOUT ANY WARRANTY, AND ALL WARRANTIES,
   WHETHER EXPRESSED OR IMPLIED, INCLUDING MERCHANTABILITY AND FITNESS FOR
   PURPOSE, ARE DISCLAIMED.

  ==============================================================================
*/

#ifndef PIP_DEMO_UTILITIES_INCLUDED
#define PIP_DEMO_UTILITIES_INCLUDED 1

#include <JuceHeader.h>
namespace mse {
//==============================================================================
/*
 This file contains a bunch of miscellaneous utilities that are
 used by the various demos.
 */

//==============================================================================
inline Colour getRandomColour (float brightness) noexcept
{
    return Colour::fromHSV (Random::getSystemRandom().nextFloat(), 0.5f, brightness, 1.0f);
}

inline Colour getRandomBrightColour() noexcept  { return getRandomColour (0.8f); }
inline Colour getRandomDarkColour() noexcept    { return getRandomColour (0.3f); }

inline Colour getUIColourIfAvailable (LookAndFeel_V4::ColourScheme::UIColour uiColour, Colour fallback = Colour (0xff4d4d4d)) noexcept
{
    if (auto* v4 = dynamic_cast<LookAndFeel_V4*> (&LookAndFeel::getDefaultLookAndFeel()))
        return v4->getCurrentColourScheme().getUIColour (uiColour);
    
    return fallback;
}

inline String toString(bool b) {
    return b ? String("true") : String("false");
}

template<class T>
inline bool approx_equal(T v1, T v2) {
    return std::abs(v1 - v2) < .00000001;
}

template<class T>
inline bool isPresentInSortedVector(const std::vector<T> &vector, T toFind)  {
    return std::binary_search(vector.begin(), vector.end(), toFind);
}

template< typename T >
inline juce::String int_to_hex( T i )
{
  std::stringstream stream;
  stream //<< "0x"
         //<< std::setfill ('0') << std::setw(sizeof(T)*2)
         << std::hex << i;
  return String(stream.str());
}


//==============================================================================
#if JUCE_MODULE_AVAILABLE_juce_gui_extra
inline CodeEditorComponent::ColourScheme getDarkCodeEditorColourScheme()
{
    struct Type
    {
        const char* name;
        juce::uint32 colour;
    };
    
    const Type types[] =
    {
        { "Error",              0xffe60000 },
        { "Comment",            0xff72d20c },
        { "Keyword",            0xffee6f6f },
        { "Operator",           0xffc4eb19 },
        { "Identifier",         0xffcfcfcf },
        { "Integer",            0xff42c8c4 },
        { "Float",              0xff885500 },
        { "String",             0xffbc45dd },
        { "Bracket",            0xff058202 },
        { "Punctuation",        0xffcfbeff },
        { "Preprocessor Text",  0xfff8f631 }
    };
    
    CodeEditorComponent::ColourScheme cs;
    
    for (auto& t : types)
        cs.set (t.name, Colour (t.colour));
    
    return cs;
}

inline CodeEditorComponent::ColourScheme getLightCodeEditorColourScheme()
{
    struct Type
    {
        const char* name;
        juce::uint32 colour;
    };
    
    const Type types[] =
    {
        { "Error",              0xffcc0000 },
        { "Comment",            0xff00aa00 },
        { "Keyword",            0xff0000cc },
        { "Operator",           0xff225500 },
        { "Identifier",         0xff000000 },
        { "Integer",            0xff880000 },
        { "Float",              0xff885500 },
        { "String",             0xff990099 },
        { "Bracket",            0xff000055 },
        { "Punctuation",        0xff004400 },
        { "Preprocessor Text",  0xff660000 }
    };
    
    CodeEditorComponent::ColourScheme cs;
    
    for (auto& t : types)
        cs.set (t.name, Colour (t.colour));
    
    return cs;
}
#endif

//==============================================================================
// This is basically a sawtooth wave generator - maps a value that bounces between
// 0.0 and 1.0 at a random speed
struct BouncingNumber
{
    virtual ~BouncingNumber() = default;
    
    float getValue() const
    {
        double v = fmod (phase + speed * Time::getMillisecondCounterHiRes(), 2.0);
        return (float) (v >= 1.0 ? (2.0 - v) : v);
    }
    
protected:
    double speed = 0.0004 + 0.0007 * Random::getSystemRandom().nextDouble(),
    phase = Random::getSystemRandom().nextDouble();
};

struct SlowerBouncingNumber final : public BouncingNumber
{
    SlowerBouncingNumber()
    {
        speed *= 0.3;
    }
};

inline std::unique_ptr<InputSource> makeInputSource (const URL& url)
{
    if (const auto doc = AndroidDocument::fromDocument (url))
        return std::make_unique<AndroidDocumentInputSource> (doc);
    
#if ! JUCE_IOS
    if (url.isLocalFile())
        return std::make_unique<FileInputSource> (url.getLocalFile());
#endif
    
    return std::make_unique<URLInputSource> (url);
}

inline std::unique_ptr<OutputStream> makeOutputStream (const URL& url)
{
    if (const auto doc = AndroidDocument::fromDocument (url))
        return doc.createOutputStream();
    
#if ! JUCE_IOS
    if (url.isLocalFile())
        return url.getLocalFile().createOutputStream();
#endif
    
    return url.createOutputStream();
}

}
#endif   // PIP_DEMO_UTILITIES_INCLUDED
