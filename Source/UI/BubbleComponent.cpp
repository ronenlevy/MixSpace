#include "BubbleComponent.h"
#include "../AudioAnalysis/AudioAnalayzer.h"
#include <cmath>

BubbleComponent::BubbleComponent(BubbleState& bubble_state): state (bubble_state)
{
    setSize (160, 160);
}

void BubbleComponent::updateSizeByVolume(float currentLevel) {
    auto smoothedLevel = audioAnalyzer.analyzeVolume(currentLevel);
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

void BubbleComponent::updateStereoWidth (float currentStereoWidth)
{
    auto smoothedStereoWidth = audioAnalyzer.analyzeStereoWidth (currentStereoWidth);
    state.setStereoWidth (smoothedStereoWidth);
}

void BubbleComponent::updateStereoCorrelation (float currentStereoCorrelation)
{
    auto smoothedStereoCorrelation = audioAnalyzer.analyzeStereoCorrelation (currentStereoCorrelation);
    state.setStereoCorrelation (smoothedStereoCorrelation);
}

void BubbleComponent::updatePositionByPanning (juce::Rectangle<int> parentBounds)
{
    // Large enough to contain the biggest possible bubble (radius up to 150,
    // width multiplier up to 4.7x) without JUCE clipping the ellipse to the
    // component's own bounds.
    const int bubbleWidth = 1420;
    const int bubbleHeight = 310;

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

    const auto y = centreY - bubbleSize / 2.0f;

    setTopLeftPosition (getX(), static_cast<int> (y));
}

void BubbleComponent::paint (juce::Graphics& g)
{
    if (visible) {
        ///// just initiate the alpha and radius to //////
        ///// not call the function every time in the scope /////
        const auto alpha = state.getAlpha() * 0.5f; /// 0.5 makes transparenty in the feuture this will be the measure for who is closer!!! so when ill do it i want that the 0.5 will be changed to a number that will get evaluated by how close the instrument/channel is comper to all of the others
        const auto radius = state.getRadius();
        ///// ---------------------------- /////

        ///// this will change when panning /////
        const auto centre = getLocalBounds().toFloat().getCentre();
        ///// ---------------------------- /////


        const auto stereoWidth = state.getStereoWidth();
        const auto stereoCorrelation = state.getStereoCorrelation();

        // const bool shouldSplitStereo = stereoWidth > 0.8f && stereoCorrelation < 0.2f;
        const bool shouldSplitStereo = false;

        if (shouldSplitStereo)
        {
            const auto distance = juce::jmap (stereoWidth,
                                  0.7f, 1.0f,
                                  radius * 1.1f,
                                  radius * 5.4f);

            juce::Rectangle<float> leftBubble {
                centre.x - distance - radius,
                centre.y - radius,
                radius * 2.0f,
                radius * 2.0f
            };

            juce::Rectangle<float> rightBubble {
                centre.x + distance - radius,
                centre.y - radius,
                radius * 2.0f,
                radius * 2.0f
            };

            g.setColour (state.getColour().withAlpha (alpha));
            g.fillEllipse (leftBubble);
            g.fillEllipse (rightBubble);

            g.setColour (juce::Colours::white.withAlpha (alpha));
            g.drawEllipse (leftBubble, 2.0f);
            g.drawEllipse (rightBubble, 2.0f);
        }
        else
        {
            // High correlation (near +1) means the two channels are near-identical,
            // i.e. a narrow/mono-like source -> circle. Low/negative correlation
            // means a decorrelated, genuinely wide stereo source -> flattened ellipse.
            // Boosted so it only takes a bit of real decorrelation to reach a fully
            // flattened ellipse, instead of needing near-total decorrelation.
            constexpr float widthSensitivity = 3.0f;
            const auto decorrelation = juce::jlimit (0.0f, 1.0f,
                (1.0f - juce::jlimit (-1.0f, 1.0f, stereoCorrelation)) * 0.5f * widthSensitivity);

            const auto widthMultiplier = juce::jmap (decorrelation, 0.0f, 1.0f, 1.0f, 4.7f);

            juce::Rectangle<float> bubbleBounds {
                centre.x - radius * widthMultiplier,
                centre.y - radius,
                radius * 2.0f * widthMultiplier,
                radius * 2.0f
            };

            g.setColour (state.getColour().withAlpha (alpha));
            g.fillEllipse (bubbleBounds);

            g.setColour (juce::Colours::white.withAlpha (alpha));
            g.drawEllipse (bubbleBounds, 2.0f);
            g.setColour (juce::Colours::black);
            g.setFont (25.0f);
            g.drawFittedText (state.getName(),
                              bubbleBounds.toNearestInt(),
                              juce::Justification::centred,
                              1);
        }
    }
}

void BubbleComponent::resized()
{
}