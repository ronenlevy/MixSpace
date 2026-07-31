#pragma once
#include <juce_core/juce_core.h>

class AudioAnalyzer
{
public:
    float analyzeVolume (float currentLevel, float currentFreq);
    float analyzePanning(float currentPan);
    float analyzeFrequency (float currentFreq);
    float analyzeStereoCorrelation (float currentStereoCorrelation);
    float analyzeCrestFactor (float currentCrestFactor);

private:
    static float loudnessWeightFor (float frequencyHz);

    float smoothedLevel = 0.0f;
    float smoothedPan = 0.0f;
    float smoothedFreq { 0.0f };
    float smoothedStereoCorrelation { 1.0f };
    float smoothedCrestFactor { 1.0f };

    static constexpr float levelGain = 9.0f;
    static constexpr float attackCoeff = 0.8f;
    static constexpr float releaseCoeff = 0.15f;
    static constexpr float panSmoothCoeff = 0.02f;
    static constexpr float freqSmoothCoeff = 0.03f;
    static constexpr float stereoCorrelationSmoothCoeff = 0.08f;

    // A-weighting (IEC 61672) pole frequencies and reference offset, used by
    // loudnessWeightFor to approximate how loud a given frequency sounds to
    // human ears relative to 1kHz.
    static constexpr float aWeightingPole1 = 20.6f;
    static constexpr float aWeightingPole2 = 107.7f;
    static constexpr float aWeightingPole3 = 737.9f;
    static constexpr float aWeightingPole4 = 12194.0f;
    static constexpr float aWeightingReferenceOffsetDb = 2.00f;
    static constexpr float loudnessWeightMin = 0.5f;
    static constexpr float loudnessWeightMax = 1.3f;
};