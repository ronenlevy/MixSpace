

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



