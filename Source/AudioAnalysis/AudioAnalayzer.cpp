

#include "AudioAnalayzer.h"



float AudioAnalyzer::analyzeVolume(float currentLevel) {
    const auto target = juce::jlimit (0.0f, 1.0f, currentLevel * levelGain);
    const auto coeff = target > smoothedLevel ? attackCoeff : releaseCoeff;
    smoothedLevel += (target - smoothedLevel) * coeff;
    return smoothedLevel;
}

float AudioAnalyzer::analyzePanning(float currentPan) {
    const auto target = juce::jlimit(-1.0f, 1.0f, currentPan);
    smoothedPan += (target - smoothedPan) * panSmoothCoeff;
    return smoothedPan;
}

float AudioAnalyzer::analyzeFrequency (float currentFreq)
{
    const auto target = juce::jlimit (80.0f, 2000.0f, currentFreq);
    smoothedFreq += (target - smoothedFreq) * freqSmoothCoeff;
    return smoothedFreq;
}


float AudioAnalyzer::analyzeStereoWidth (float currentStereoWidth)
{
    const auto target = juce::jlimit (0.0f, 1.0f, currentStereoWidth);
    smoothedStereoWidth += (target - smoothedStereoWidth) * stereoWidthSmoothCoeff;
    return smoothedStereoWidth;
}

float AudioAnalyzer::analyzeStereoCorrelation (float currentStereoCorrelation)
{
    const auto target = juce::jlimit (-1.0f, 1.0f, currentStereoCorrelation);
    smoothedStereoCorrelation += (target - smoothedStereoCorrelation) * stereoCorrelationSmoothCoeff;
    return smoothedStereoCorrelation;
}