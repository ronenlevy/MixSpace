#pragma once
#include <juce_core/juce_core.h>

class AudioAnalyzer
{
public:
    float analyzeVolume (float currentLevel);
    float analyzePanning(float currentPan);
    float analyzeFrequency (float currentFreq);
    float analyzeStereoCorrelation (float currentStereoCorrelation);

private:
    float smoothedLevel = 0.0f;
    float smoothedPan = 0.0f;
    float smoothedFreq { 0.0f };
    float freqSmoothCoeff { 0.08f };
    float smoothedStereoCorrelation { 1.0f };
    float stereoCorrelationSmoothCoeff { 0.08f };

    static constexpr float levelGain = 4.0f;
    static constexpr float attackCoeff = 0.6f;
    static constexpr float releaseCoeff = 0.15f;
    static constexpr float panSmoothCoeff = 0.2f;
};