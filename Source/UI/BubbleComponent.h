

#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include "../Models/BubbleState.h"
#include "../AudioAnalysis/AudioAnalayzer.h"
#include "../Constants/DefaultValues.h"


class BubbleComponent : public juce::Component
{
public:
    BubbleComponent(BubbleState& newState);

    void paint (juce::Graphics& g) override;

    void resized() override;

    void updateSizeByVolume(float currentLevel);

    void updatePanning(float currentPan);

    void updateVisibility();

    void updatePositionByPanning (juce::Rectangle<int> parentBounds);



    bool visible = true;
    BubbleState state;
    AudioAnalyzer audioAnalyzer;
private:


    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (BubbleComponent)
};


