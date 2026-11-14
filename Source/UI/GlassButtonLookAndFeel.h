#pragma once
#include <juce_gui_basics/juce_gui_basics.h>

class GlassButtonLookAndFeel : public juce::LookAndFeel_V4
{
public:
    static inline const juce::Identifier strongFillProperty { "strongFill" };
    static inline const juce::Identifier plainOnHoverProperty { "plainOnHover" };

    static inline const juce::Colour neutralFill { 0xff303030 };    // The dark grey

    void drawButtonBackground (juce::Graphics& g, juce::Button& button,
                                const juce::Colour& backgroundColour,
                                bool shouldDrawButtonAsHighlighted,
                                bool shouldDrawButtonAsDown) override;

private:

    struct FillAlphas
    {
        float atRest;
        float hovered;
        float pressed;
    };

    static constexpr FillAlphas normalFillAlphas { 0.28f, 0.42f, 0.55f };
    static constexpr FillAlphas strongFillAlphas { 0.55f, 0.70f, 0.85f };

    static constexpr float disabledAlphaMultiplier = 0.45f;
    static constexpr float outlineAlpha = 0.8f;
    static constexpr float outlineWidth = 1.4f;
};
