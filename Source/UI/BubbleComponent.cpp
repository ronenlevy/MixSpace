#include "BubbleComponent.h"
#include "../AudioAnalysis/AudioAnalayzer.h"

BubbleComponent::BubbleComponent(BubbleState& bubble_state): state (bubble_state)
{
    // starting a bubble with a size that change imidiatly //
    // setOpaque (false);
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
    const int bubbleWidth = 320;
    const int bubbleHeight = 160;

    const auto pan = state.getPan();

    const auto x = juce::jmap (pan,
                               -1.0f, 1.0f,
                               0.0f, static_cast<float> (parentBounds.getWidth() - bubbleWidth));

    const auto y = parentBounds.getCentreY() - bubbleHeight / 2;

    setBounds (static_cast<int> (x), y, bubbleWidth, bubbleHeight);
}

void BubbleComponent::updatePositionByFrequency (juce::Rectangle<int> parentBounds)
{
    const auto bubbleSize = getHeight();
    const auto freq = state.getFrequency();

    const float minFreq = 80.0f;
    const float maxFreq = 200.0f; // הכי גבוה שיופיע למעלה

    const float topY = 40.0f;
    const float bottomY = static_cast<float> (parentBounds.getHeight() - bubbleSize - 40);

    const auto limitedFreq = juce::jlimit (minFreq, maxFreq, freq);

    const auto y = juce::jmap (limitedFreq,
                               minFreq, maxFreq,
                               bottomY, topY);

    setTopLeftPosition (getX(), static_cast<int> (y));
}

void BubbleComponent::paint (juce::Graphics& g)
{
    if (visible) {
        ///// just initiate the alpha and radius to //////
        ///// not call the function every time in the scope /////
        const auto alpha = state.getAlpha();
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
            const auto widthMultiplier = juce::jmap (stereoWidth,
                                                     0.0f, 1.0f,
                                                     1.0f, 4.7f);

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

            g.setFont (14.0f);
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