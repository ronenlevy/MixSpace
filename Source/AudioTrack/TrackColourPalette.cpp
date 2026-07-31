#include "TrackColourPalette.h"
#include <array>

juce::Colour TrackColourPalette::colourFor (int trackIndex)
{
    static const std::array<juce::Colour, 11> colours {
        juce::Colour::fromHSV (0.00f,  0.75f, 0.90f, 1.0f), // red
        juce::Colour::fromHSV (0.58f,  0.75f, 0.95f, 1.0f), // sky blue
        juce::Colour::fromHSV (0.14f,  0.80f, 0.80f, 1.0f), // amber
        juce::Colour::fromHSV (0.50f,  0.70f, 0.85f, 1.0f), // teal
        juce::Colour::fromHSV (0.07f,  0.60f, 0.55f, 1.0f), // brown
        juce::Colour::fromHSV (0.22f,  0.70f, 0.78f, 1.0f), // chartreuse
        juce::Colour::fromHSV (0.76f,  0.70f, 0.90f, 1.0f), // purple
        juce::Colour::fromHSV (0.66f,  0.80f, 0.95f, 1.0f), // blue
        juce::Colour::fromHSV (0.095f, 0.90f, 0.95f, 1.0f), // orange
        juce::Colour::fromHSV (0.87f,  0.75f, 0.92f, 1.0f), // magenta
        juce::Colour::fromHSV (0.95f,  0.85f, 0.90f, 1.0f), // rose
    };

    return colours[(size_t) trackIndex % colours.size()];
}

