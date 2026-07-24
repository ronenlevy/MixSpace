#pragma once

#include <juce_core/juce_core.h>
#include "../Constants/DefaultValues.h"

/**
 * Live-tunable parameters for the Texture NCA background. NcaEngine only
 * ever reads this; whoever wants to change the background's behaviour
 * only ever writes to it.
 */
class NcaParams
{
public:
    NcaParams() = default;

    void setStepsPerFrame (int newStepsPerFrame)
    {
        stepsPerFrame = juce::jlimit (1, 16, newStepsPerFrame);
    }
    int getStepsPerFrame() const { return stepsPerFrame; }

    void setBaselineSpeed (float newSpeed)
    {
        baselineSpeed = juce::jlimit (0.0f, 1.0f, newSpeed);
    }
    float getBaselineSpeed() const { return baselineSpeed; }

private:
    int stepsPerFrame = DefaultNca::stepsPerFrame;
    float baselineSpeed = DefaultNca::baselineSpeed;
};
