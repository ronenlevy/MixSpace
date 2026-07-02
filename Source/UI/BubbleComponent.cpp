#include "BubbleComponent.h"

BubbleComponent::BubbleComponent(BubbleState& statee): state (statee)
{
    setSize (140, 140);
}

void BubbleComponent::setState (const BubbleState& newState)
{
    state = newState;
    repaint();
}

void BubbleComponent::paint (juce::Graphics& g)
{
    if (state.getIsVisible()) {
        const auto alpha = state.getAlpha();
        const auto radius = state.getRadius();

        const auto centre = getLocalBounds().toFloat().getCentre();

        juce::Rectangle<float> bubbleBounds {
            centre.x - radius,
            centre.y - radius,
            radius * 2.0f,
            radius * 2.0f
        };

        g.setColour (state.getColour().withAlpha (alpha));
        g.fillEllipse (bubbleBounds);

        g.setColour (juce::Colours::white.withAlpha (alpha));
        g.drawEllipse (bubbleBounds, 2.0f);

        g.setColour (juce::Colours::white.withAlpha (alpha));
        g.setFont (14.0f);
        g.drawFittedText (state.getName(),
                          bubbleBounds.toNearestInt(),
                          juce::Justification::centred,
                          1);
    }
}

void BubbleComponent::resized()
{
}