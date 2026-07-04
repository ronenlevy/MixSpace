#include "BubbleComponent.h"
#include "../AudioAnalysis/AudioAnalayzer.h"

BubbleComponent::BubbleComponent(BubbleState& bubble_state): state (bubble_state)
{
    // starting a bubble with a size that change imidiatly //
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

void BubbleComponent::updatePositionByPanning (juce::Rectangle<int> parentBounds)
{
    const auto bubbleSize = getWidth();
    const auto pan = state.getPan();

    const auto x = juce::jmap (pan,
                               -1.0f, 1.0f,
                               0.0f, static_cast<float> (parentBounds.getWidth() - bubbleSize));

    const auto y = parentBounds.getCentreY() - bubbleSize / 2;

    setBounds (static_cast<int> (x), y, bubbleSize, bubbleSize);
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


        juce::Rectangle<float> bubbleBounds {
            centre.x - radius,
            centre.y - radius,
            radius * 2.0f, // when the sound is wider we will change the 2.0 to the width value
            radius * 2.0f // you can keep it always 2 because this is the diameter (coter)
        };

        ///// setting colors and font - might change latter /////
        g.setColour (state.getColour().withAlpha (alpha));
        g.fillEllipse (bubbleBounds);

        g.setColour (juce::Colours::white.withAlpha (alpha));
        g.drawEllipse (bubbleBounds, 2.0f);

        g.setFont (14.0f);
        g.drawFittedText (state.getName(),
                          bubbleBounds.toNearestInt(),
                          juce::Justification::centred,
                          1);
        //// ----------------------------------------------/////
    }
}

void BubbleComponent::resized()
{
}