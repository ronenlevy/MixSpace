

#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include "../Models/BubbleState.h"
#include "../AudioAnalysis/AudioAnalayzer.h"
#include "../Constants/DefaultValues.h"


class BubbleComponent : public juce::Component
{
public:
    BubbleComponent(BubbleState& newState);

    void updateSizeByVolume(float currentLevel);

    void updatePanning(float currentPan);

    void updateFrequency (float currentFreq);

    void updateStereoWidth (float currentStereoWidth);

    void updateStereoCorrelation (float currentStereoCorrelation);

    void updatePositionByPanning (juce::Rectangle<int> parentBounds);

    void updatePositionByFrequency (juce::Rectangle<int> parentBounds);

    void paint (juce::Graphics& g) override;

    void resized() override;



    bool visible = true;
    BubbleState& state;
    AudioAnalyzer audioAnalyzer;
private:


    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (BubbleComponent)
};


