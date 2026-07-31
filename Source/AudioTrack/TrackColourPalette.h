#pragma once
#include <juce_gui_basics/juce_gui_basics.h>

// Fixed, ordered set of colours assigned to tracks by load order, instead of
// a random hue per track -- random hues were hard to tell apart
// consistently, and HSV "brightness" isn't perceptually uniform across hue
// (a yellow and a blue at the same numeric brightness don't read as equally
// light), so brightness is tuned per swatch here rather than held fixed like
// the old random version did.
namespace TrackColourPalette
{
    // Cycles back to the start past the last colour in the palette.
    juce::Colour colourFor (int trackIndex);
}
