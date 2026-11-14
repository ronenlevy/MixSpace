#pragma once
#include <juce_gui_basics/juce_gui_basics.h>

/**
 * A stylised 2-way studio monitor (cabinet outline, tweeter, woofer) drawn
 * to fill whatever bounds it is given. Purely decorative: it marks where the
 * left and right speakers sit in the mix space, and never takes mouse
 * clicks. Where it goes and how big it is are its owner's decision.
 */
class StudioMonitorComponent : public juce::Component
{
public:
    StudioMonitorComponent();

    void paint (juce::Graphics& g) override;

private:
    static constexpr float strokeWidth = 2.0f;
    static constexpr float outlineAlpha = 0.85f;

    static constexpr float cabinetCornerRadius = 6.0f;
    static constexpr float cabinetFillAlpha = 0.07f;

    static constexpr float tweeterDiameterRatio = 0.28f;
    static constexpr float tweeterCentreYRatio = 0.28f;
    static constexpr float wooferDiameterRatio = 0.55f;
    static constexpr float wooferCentreYRatio = 0.68f;

    void drawDriver (juce::Graphics& g, juce::Rectangle<float> cabinet,
                     float diameterRatio, float centreYRatio) const;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (StudioMonitorComponent)
};
