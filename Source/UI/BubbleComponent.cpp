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
    // Large enough to contain the biggest possible bubble without JUCE
    // clipping the ellipse to the component's own bounds -- derived from
    // BubbleState::maxRadius and maxWidthMultiplier (the same values paint()
    // uses), plus a small margin.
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
    const float maxFreq = 15000.0f; // not the  full range of human hearing (maybe ill change to 20k in the future)

    const auto limitedFreq = juce::jlimit (minFreq, maxFreq, freq);

    // Logarithmic scale: pitch perception is logarithmic (equal ratios, not
    // equal differences), so map log-frequency to Y rather than raw Hz.
    // Mapped to the bubble's centre (not its top-left corner), so it can
    // actually reach the true top/bottom edges of the window.
    const auto centreY = juce::jmap (std::log (limitedFreq),
                                     std::log (minFreq), std::log (maxFreq),
                                     static_cast<float> (parentBounds.getHeight()), 0.0f);

    const auto y = centreY - bubbleSize / 2.0f + static_cast<float> (parentBounds.getY());

    setTopLeftPosition (getX(), static_cast<int> (y));
}

void BubbleComponent::paint (juce::Graphics& g)
{
    if (visible) {
        ///// just initiate the alpha and radius to //////
        ///// not call the function every time in the scope /////
        // Forwardness (relative front-to-back rank among currently active
        // tracks, from DepthRanker via MainComponent) drives how opaque the
        // bubble is: more "forward" stays closer to solid so it can actually
        // cover what's behind it, not just look a bit less see-through.
        // Paint order (MainComponent reorders z-order with toFront() using
        // the same ranking) is the other half of that -- opacity alone can't
        // fake occlusion if a further-back bubble still paints on top.
        constexpr float minForwardnessOpacity = 0.4f;
        constexpr float maxForwardnessOpacity = 0.97f;
        const auto forwardnessOpacity = juce::jmap (state.getForwardness(),
            0.0f, 1.0f, minForwardnessOpacity, maxForwardnessOpacity);
        const auto alpha = state.getAlpha() * forwardnessOpacity;
        const auto radius = state.getRadius();
        ///// ---------------------------- /////

        ///// this will change when panning /////
        const auto centre = getLocalBounds().toFloat().getCentre();
        ///// ---------------------------- /////


        const auto stereoCorrelation = state.getStereoCorrelation();

        // High correlation (near +1) means the two channels are near-identical,
        // i.e. a narrow/mono-like source -> circle. Low/negative correlation
        // means a decorrelated, genuinely wide stereo source -> flattened ellipse.
        // Boosted so it only takes a bit of real decorrelation to reach a fully
        // flattened ellipse, instead of needing near-total decorrelation.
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

        // Dense/vivid at the centre, fading toward pale near the rim --
        // brightness stays constant (so it never drifts toward black);
        // saturation and alpha drop instead. The gradient's reach is tied to
        // the wider (horizontal) extent, not just the vertical radius, so
        // flattened/wide ellipses fade across their full width instead of
        // showing a small coloured core surrounded by flat white.
        //
        // How much alpha survives out at the rim is also tied to forwardness:
        // overlaps between bubbles happen near the rim, not the centre, so a
        // fixed rim fade would undercut occlusion right where it matters --
        // a forward bubble needs to stay solid out to its edge to actually
        // block what's behind it there, while a further-back bubble should
        // keep fading out, reinforcing that it sits behind.
        constexpr float minRimAlphaRetention = 0.45f;
        constexpr float maxRimAlphaRetention = 0.97f;
        const auto rimAlphaRetention = juce::jmap (state.getForwardness(),
            0.0f, 1.0f, minRimAlphaRetention, maxRimAlphaRetention);

        const auto baseColour = state.getColour();
        juce::ColourGradient centreToEdgeGradient (
            baseColour.withSaturation (1.0f).withAlpha (alpha), centre.x, centre.y,
            baseColour.withSaturation (0.3f).withAlpha (alpha * rimAlphaRetention),
            centre.x + radius * widthMultiplier, centre.y,
            true);

        g.setGradientFill (centreToEdgeGradient);
        g.fillEllipse (bubbleBounds);

        g.setColour (juce::Colours::white.withAlpha (alpha));
        g.drawEllipse (bubbleBounds, juce::jmax (1.0f, radius * 0.02f));
        g.setColour (juce::Colours::white);
        g.setFont (juce::jmax (10.0f, radius * 0.3f));
        g.drawFittedText (state.getName(),
                          bubbleBounds.toNearestInt(),
                          juce::Justification::centred,
                          1);
    }
}

void BubbleComponent::resized()
{
}