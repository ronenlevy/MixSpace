

#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include "../Models/BubbleState.h"
#include "../AudioAnalysis/AudioAnalayzer.h"
#include "../AudioAnalysis/DepthRanker.h"
#include "../Constants/DefaultValues.h"


class BubbleComponent : public juce::Component
{
public:
    BubbleComponent(BubbleState& newState);

    void updateSizeByVolume (float currentLevel, float currentFreq);

    void updatePanning(float currentPan);

    void updateFrequency (float currentFreq);

    void updateStereoCorrelation (float currentStereoCorrelation);

    void updateCrestFactor (float currentCrestFactor);

    void updateForwardness (float newForwardness);

    void updatePositionByPanning (juce::Rectangle<int> parentBounds);

    void updatePositionByFrequency (juce::Rectangle<int> parentBounds);

    void paint (juce::Graphics& g) override;

    void resized() override;

    DepthCue currentDepthCue() const;

    bool visible = false;
    BubbleState& state;
    AudioAnalyzer audioAnalyzer;
private:

    static constexpr float maxWidthMultiplier = 4.7f;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (BubbleComponent)
};


