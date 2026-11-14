#include "TrackColourPalette.h"
#include <array>

juce::Colour TrackColourPalette::colourFor (int trackIndex)
{
    static const std::array<juce::Colour, 11> colours {
        juce::Colour::fromHSV (0.00f,  0.52f, 0.66f, 1.0f), // red
        juce::Colour::fromHSV (0.58f,  0.42f, 0.62f, 1.0f), // sky blue
        juce::Colour::fromHSV (0.14f,  0.52f, 0.60f, 1.0f), // amber
        juce::Colour::fromHSV (0.50f,  0.40f, 0.55f, 1.0f), // teal
        juce::Colour::fromHSV (0.07f,  0.50f, 0.48f, 1.0f), // brown
        juce::Colour::fromHSV (0.22f,  0.45f, 0.56f, 1.0f), // chartreuse
        juce::Colour::fromHSV (0.76f,  0.34f, 0.60f, 1.0f), // purple
        juce::Colour::fromHSV (0.66f,  0.40f, 0.60f, 1.0f), // blue
        juce::Colour::fromHSV (0.095f, 0.58f, 0.68f, 1.0f), // orange
        juce::Colour::fromHSV (0.87f,  0.36f, 0.60f, 1.0f), // magenta
        juce::Colour::fromHSV (0.95f,  0.45f, 0.66f, 1.0f), // rose
    };

    return colours[(size_t) trackIndex % colours.size()];
}

