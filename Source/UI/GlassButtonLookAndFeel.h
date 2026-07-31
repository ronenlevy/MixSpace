#pragma once
#include <juce_gui_basics/juce_gui_basics.h>

// Draws buttons as translucent, thin-white-stroked "glass" pills instead of
// flat filled rectangles -- matches the bubbles' established rendering
// language elsewhere in this app (soft translucent fill, crisp white
// outline, no hard edges or shadows), rather than a flat corporate button
// style. Shared across screens (start screen, track strip), so it lives on
// its own rather than nested in either one.
class GlassButtonLookAndFeel : public juce::LookAndFeel_V4
{
public:
    void drawButtonBackground (juce::Graphics& g, juce::Button& button,
                                const juce::Colour& backgroundColour,
                                bool shouldDrawButtonAsHighlighted,
                                bool shouldDrawButtonAsDown) override;
};
