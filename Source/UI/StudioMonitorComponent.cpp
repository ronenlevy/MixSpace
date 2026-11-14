#include "StudioMonitorComponent.h"

StudioMonitorComponent::StudioMonitorComponent()
{
    setInterceptsMouseClicks (false, false);
}

void StudioMonitorComponent::paint (juce::Graphics& g)
{
    // Inset by half the stroke so the outline isn't clipped at the
    // component's own edge.
    const auto cabinet = getLocalBounds().toFloat().reduced (strokeWidth * 0.5f);

    // Dark cabinet silhouette with a crisp white outline and driver circles
    // on top -- reads as an actual speaker rather than just an empty frame.
    g.setColour (juce::Colours::black.withAlpha (cabinetFillAlpha));
    g.fillRoundedRectangle (cabinet, cabinetCornerRadius);

    g.setColour (juce::Colours::white.withAlpha (outlineAlpha));
    g.drawRoundedRectangle (cabinet, cabinetCornerRadius, strokeWidth);

    // Tweeter (small, upper driver) and woofer (larger, lower driver) --
    // matching a real 2-way studio monitor's driver layout.
    drawDriver (g, cabinet, tweeterDiameterRatio, tweeterCentreYRatio);
    drawDriver (g, cabinet, wooferDiameterRatio, wooferCentreYRatio);
}

void StudioMonitorComponent::drawDriver (juce::Graphics& g, juce::Rectangle<float> cabinet,
                                         float diameterRatio, float centreYRatio) const
{
    const auto diameter = cabinet.getWidth() * diameterRatio;
    const auto centre = juce::Point<float> (cabinet.getCentreX(),
                                            cabinet.getY() + cabinet.getHeight() * centreYRatio);

    g.drawEllipse (juce::Rectangle<float> (diameter, diameter).withCentre (centre), strokeWidth);
}
