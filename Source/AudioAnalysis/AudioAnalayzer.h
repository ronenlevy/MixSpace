#pragma once

#include <juce_core/juce_core.h>

class AudioAnalyzer
{
public:
    float analyzeVolume (float currentLevel);
    float analyzePanning(float currentPan);

private:
    float smoothedLevel = 0.0f;
    float smoothedPan = 0.0f;
    static constexpr float levelGain = 4.0f;
    static constexpr float attackCoeff = 0.6f;
    static constexpr float releaseCoeff = 0.15f;
    static constexpr float panSmoothCoeff = 0.2f;
};