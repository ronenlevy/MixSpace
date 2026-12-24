#include "BubbleComponent.h"
#include "../AudioAnalysis/AudioAnalayzer.h"
#include <cmath>

BubbleComponent::BubbleComponent(BubbleState& bubble_state): state (bubble_state)
{
    setSize (160, 160);
}

void BubbleComponent::updateSizeByVolume (float currentLevel, float currentFreq) {
    auto smoothedLevel = audioAnalyzer.analyzeVolume (currentLevel, currentFreq);
    state.setVolume (smoothedLevel);
    visible = (smoothedLevel > DefaultBubble::silenceThresholdVisibility);
}

void BubbleComponent::updatePanning(float currentPan) {
    auto smoothedPan = audioAnalyzer.analyzePanning(currentPan);
    state.setPan(smoothedPan);
}

void BubbleComponent::updateFrequency (float currentFreq)
{
    auto smoothedFreq = audioAnalyzer.analyzeFrequency (currentFreq);
    state.setFrequency (smoothedFreq);
}

void BubbleComponent::updateStereoCorrelation (float currentStereoCorrelation)
{
    auto smoothedStereoCorrelation = audioAnalyzer.analyzeStereoCorrelation (currentStereoCorrelation);
    state.setStereoCorrelation (smoothedStereoCorrelation);
}

void BubbleComponent::updateCrestFactor (float currentCrestFactor)
{
    auto smoothedCrestFactor = audioAnalyzer.analyzeCrestFactor (currentCrestFactor);
    state.setCrestFactor (smoothedCrestFactor);
}

void BubbleComponent::updateForwardness (float newForwardness)
{
    state.setForwardness (newForwardness);
}

DepthCue BubbleComponent::currentDepthCue() const
{
    return { state.getVolume(), state.getCrestFactor(), state.getFrequency() };
}

void BubbleComponent::updatePositionByPanning (juce::Rectangle<int> parentBounds)
{
    constexpr int sizeMargin = 10;
    const int bubbleWidth = (int) (BubbleState::maxRadius * 2.0f * maxWidthMultiplier) + sizeMargin;
    const int bubbleHeight = (int) (BubbleState::maxRadius * 2.0f) + sizeMargin;

    constexpr float panSensitivity = 2.0f;
    const auto pan = juce::jlimit (-1.0f, 1.0f, state.getPan() * panSensitivity);

    const auto centreX = juce::jmap (pan,
                                     -1.0f, 1.0f,
                                     0.0f, static_cast<float> (parentBounds.getWidth()));

    const auto x = centreX - bubbleWidth / 2.0f;
    const auto y = parentBounds.getCentreY() - bubbleHeight / 2;

    setBounds (static_cast<int> (x), y, bubbleWidth, bubbleHeight);
}

void BubbleComponent::updatePositionByFrequency (juce::Rectangle<int> parentBounds)
{
    const auto bubbleSize = getHeight();
    const auto freq = state.getFrequency();

    const float minFreq = 20.0f;
    const float maxFreq = 15000.0f;

    const auto limitedFreq = juce::jlimit (minFreq, maxFreq, freq);

    const auto centreY = juce::jmap (std::log (limitedFreq),
                                     std::log (minFreq), std::log (maxFreq),
                                     static_cast<float> (parentBounds.getHeight()), 0.0f);

    const auto y = centreY - bubbleSize / 2.0f + static_cast<float> (parentBounds.getY());

    setTopLeftPosition (getX(), static_cast<int> (y));
}

void BubbleComponent::paint (juce::Graphics& g)
{
    if (visible) {
        constexpr float minForwardnessOpacity = 0.82f;
        constexpr float maxForwardnessOpacity = 1.0f;
        const auto forwardnessOpacity = juce::jmap (state.getForwardness(),
            0.0f, 1.0f, minForwardnessOpacity, maxForwardnessOpacity);
        const auto alpha = forwardnessOpacity;
        const auto radius = state.getRadius();

        const auto centre = getLocalBounds().toFloat().getCentre();


        const auto stereoCorrelation = state.getStereoCorrelation();

        constexpr float widthSensitivity = 3.0f;
        const auto decorrelation = juce::jlimit (0.0f, 1.0f,
            (1.0f - juce::jlimit (-1.0f, 1.0f, stereoCorrelation)) * 0.5f * widthSensitivity);

        const auto widthMultiplier = juce::jmap (decorrelation, 0.0f, 1.0f, 1.0f, maxWidthMultiplier);

        juce::Rectangle<float> bubbleBounds {
            centre.x - radius * widthMultiplier,
            centre.y - radius,
            radius * 2.0f * widthMultiplier,
            radius * 2.0f
        };

        constexpr float minRimAlphaRetention = 0.9f;
        constexpr float maxRimAlphaRetention = 1.0f;
        const auto rimAlphaRetention = juce::jmap (state.getForwardness(),
            0.0f, 1.0f, minRimAlphaRetention, maxRimAlphaRetention);

        constexpr float rimSaturationScale = 0.9f;
        const auto baseColour = state.getColour();
        juce::ColourGradient centreToEdgeGradient (
            baseColour.withAlpha (alpha), centre.x, centre.y,
            baseColour.withMultipliedSaturation (rimSaturationScale).withAlpha (alpha * rimAlphaRetention),
            centre.x + radius * widthMultiplier, centre.y,
            true);

        g.setGradientFill (centreToEdgeGradient);
        g.fillEllipse (bubbleBounds);

        g.setColour (juce::Colours::white);
        constexpr float minLabelFontHeight = 20.0f;
        g.setFont (juce::jmax (minLabelFontHeight, radius * 0.3f));
        g.drawFittedText (state.getName(),
                          bubbleBounds.toNearestInt(),
                          juce::Justification::centred,
                          1);
    }
}

void BubbleComponent::resized()
{
}