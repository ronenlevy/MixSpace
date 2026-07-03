#pragma once

#include <juce_core/juce_core.h>

class AudioAnalyzer
{
public:
    float updateVolume (float currentLevel);

private:
    float smoothedLevel = 0.0f;

    static constexpr float levelGain = 4.0f;
    static constexpr float attackCoeff = 0.6f;
    static constexpr float releaseCoeff = 0.15f;
};