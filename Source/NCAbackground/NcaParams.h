#pragma once
#include <juce_core/juce_core.h>
#include "../Constants/DefaultValues.h"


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
