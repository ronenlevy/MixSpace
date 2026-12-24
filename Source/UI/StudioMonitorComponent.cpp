#include "StudioMonitorComponent.h"

StudioMonitorComponent::StudioMonitorComponent()
{
    setInterceptsMouseClicks (false, false);
}

void StudioMonitorComponent::paint (juce::Graphics& g)
{
    const auto cabinet = getLocalBounds().toFloat().reduced (strokeWidth * 0.5f);

    g.setColour (juce::Colours::black.withAlpha (cabinetFillAlpha));
    g.fillRoundedRectangle (cabinet, cabinetCornerRadius);

    g.setColour (juce::Colours::white.withAlpha (outlineAlpha));
    g.drawRoundedRectangle (cabinet, cabinetCornerRadius, strokeWidth);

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
