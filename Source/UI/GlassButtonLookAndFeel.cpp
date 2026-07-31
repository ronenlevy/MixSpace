#include "GlassButtonLookAndFeel.h"

void GlassButtonLookAndFeel::drawButtonBackground (juce::Graphics& g, juce::Button& button,
                                                     const juce::Colour& backgroundColour,
                                                     bool shouldDrawButtonAsHighlighted,
                                                     bool shouldDrawButtonAsDown)
{
    const auto bounds = button.getLocalBounds().toFloat().reduced (0.5f);
    const auto cornerSize = bounds.getHeight() * 0.5f; // full pill, matching the bubbles' round softness

    const auto enabledMultiplier = button.isEnabled() ? 1.0f : 0.45f;

    // The primary action gets a noticeably stronger, more saturated fill
    // once enabled, so its accent colour actually reads as its own colour
    // rather than the same faint glass tint every secondary button uses.
    const bool isPrimary = button.getProperties().getWithDefault ("isPrimary", false);
    const auto baseFillAlpha = isPrimary
        ? (shouldDrawButtonAsDown ? 0.85f : shouldDrawButtonAsHighlighted ? 0.7f : 0.55f)
        : (shouldDrawButtonAsDown ? 0.55f : shouldDrawButtonAsHighlighted ? 0.42f : 0.28f);

    const auto fillAlpha = baseFillAlpha * enabledMultiplier;

    g.setColour (backgroundColour.withAlpha (fillAlpha));
    g.fillRoundedRectangle (bounds, cornerSize);

    g.setColour (juce::Colours::white.withAlpha (0.8f * enabledMultiplier));
    g.drawRoundedRectangle (bounds, cornerSize, 1.4f);
}
