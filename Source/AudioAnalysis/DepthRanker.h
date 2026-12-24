#pragma once
#include <vector>
#include <juce_core/juce_core.h>
#include "../Constants/DefaultValues.h"

struct DepthCue
{
    float volume = 0.0f;
    float crestFactor = 1.0f;
    float frequencyHz = 200.0f;
};

struct DepthRankResult
{
    float visualForwardness = 0.5f;
    float rankOrder = 0.5f;
};

class DepthRanker
{
public:
    std::vector<DepthRankResult> computeForwardness (const std::vector<DepthCue>& cues);

private:
    float rawScore (const DepthCue& cue) const;

    std::vector<float> smoothedVisual;
    std::vector<float> smoothedOrder;

    static constexpr float presenceCentreHz = 3000.0f;
    static constexpr float presenceWidthOctaves = 1.6f;

    static constexpr float volumeWeight = 0.45f;
    static constexpr float crestWeight = 0.35f;
    static constexpr float presenceWeight = 0.20f;

    static constexpr float scoreSensitivity = 1.8f;

    static constexpr float visualSmoothCoeff = 0.35f;

    static constexpr float rankOrderSmoothCoeff = 0.06f;
};
