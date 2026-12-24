#pragma once
#include <juce_gui_basics/juce_gui_basics.h>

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
