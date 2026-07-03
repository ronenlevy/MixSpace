

#include "AudioAnalayzer.h"



float AudioAnalyzer::updateVolume(float currentLevel) {
    const auto target = juce::jlimit (0.0f, 1.0f, currentLevel * levelGain);
    const auto coeff = target > smoothedLevel ? attackCoeff : releaseCoeff;
    smoothedLevel += (target - smoothedLevel) * coeff;
    return smoothedLevel;
}


