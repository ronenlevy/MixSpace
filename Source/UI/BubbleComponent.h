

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


    // This bubble's current depth-relevant signal, for MainComponent to
    // collect across all tracks and hand to DepthRanker -- BubbleComponent
    // owns its BubbleState, so it's the one that should read out of it.
    DepthCue currentDepthCue() const;
    // Starts hidden -- paint() shouldn't draw placeholder/default BubbleState
    // values (volume 0.5, full alpha) before the first real timer tick has
    // run updateSizeByVolume() and determined whether this track is
    // actually audible. Without this, every track flashes a default-looking
    // bubble for one frame right after loading.
    bool visible = false;
    BubbleState& state;
    AudioAnalyzer audioAnalyzer;
private:
    // How far a fully decorrelated (widest) ellipse stretches relative to
    // its radius -- used both to flatten the ellipse in paint() and to size
    // this component's bounds large enough to contain the widest possible
    // bubble without clipping. Named and shared so the two stay in sync.
    static constexpr float maxWidthMultiplier = 4.7f;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (BubbleComponent)
};


