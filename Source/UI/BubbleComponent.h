

#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include "../Models/BubbleState.h"



class BubbleComponent : public juce::Component
{
public:
    BubbleComponent(BubbleState& newState);

    void setState (const BubbleState& newState);

    void paint (juce::Graphics& g) override;

    void resized() override;
    BubbleState state;
private:


    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (BubbleComponent)
};


