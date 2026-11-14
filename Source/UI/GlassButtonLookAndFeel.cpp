#include "GlassButtonLookAndFeel.h"

void GlassButtonLookAndFeel::drawButtonBackground (juce::Graphics& g, juce::Button& button,
                                                     const juce::Colour& backgroundColour,
                                                     bool shouldDrawButtonAsHighlighted,
                                                     bool shouldDrawButtonAsDown)
{
    const auto bounds = button.getLocalBounds().toFloat().reduced (0.5f);
    const auto cornerSize = bounds.getHeight() * 0.5f;

    const bool wantsStrongFill = button.getProperties().getWithDefault (strongFillProperty, false);
    const bool wantsPlainOnHover = button.getProperties().getWithDefault (plainOnHoverProperty, false);

    const bool isInteracting = shouldDrawButtonAsHighlighted || shouldDrawButtonAsDown;
    const bool drawPlain = wantsPlainOnHover && isInteracting;

    const auto fillColour = drawPlain ? neutralFill : backgroundColour;
    const auto& alphas = (wantsStrongFill && ! drawPlain) ? strongFillAlphas : normalFillAlphas;

    const auto stateAlpha = shouldDrawButtonAsDown ? alphas.pressed
                          : shouldDrawButtonAsHighlighted ? alphas.hovered
                          : alphas.atRest;

    const auto enabledMultiplier = button.isEnabled() ? 1.0f : disabledAlphaMultiplier;

    g.setColour (fillColour.withAlpha (stateAlpha * enabledMultiplier));
    g.fillRoundedRectangle (bounds, cornerSize);

    g.setColour (juce::Colours::white.withAlpha (outlineAlpha * enabledMultiplier));
    g.drawRoundedRectangle (bounds, cornerSize, outlineWidth);
}
