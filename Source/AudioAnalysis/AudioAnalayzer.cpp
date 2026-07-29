#include "AudioAnalayzer.h"
#include <cmath>

namespace
{
    // A-weighting: standard approximation of how loud a given frequency
    // sounds to human ears relative to 1kHz (equal-loudness/Fletcher-Munson
    // curve), so a quiet bass or treble hit doesn't read as visually "as
    // loud" as an equally quiet midrange sound. Clamped so it shapes size
    // directionally without ever making a track disappear entirely.
    float loudnessWeight (float frequencyHz)
    {
        const auto f2 = frequencyHz * frequencyHz;
        const auto numerator = 12194.0f * 12194.0f * f2 * f2;
        const auto denominator = (f2 + 20.6f * 20.6f)
            * std::sqrt ((f2 + 107.7f * 107.7f) * (f2 + 737.9f * 737.9f))
            * (f2 + 12194.0f * 12194.0f);

        const auto weightDb = 20.0f * std::log10 (numerator / denominator) + 2.00f;
        const auto weight = std::pow (10.0f, weightDb / 20.0f);

        return juce::jlimit (0.5f, 1.3f, weight);
    }
}

float AudioAnalyzer::analyzeVolume (float currentLevel, float currentFreq) {
    const auto weight = loudnessWeight (juce::jlimit (20.0f, 20000.0f, currentFreq));
    const auto target = juce::jlimit (0.0f, 1.0f, currentLevel * levelGain * weight);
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
    const auto target = juce::jlimit (40.0f, 15000.0f, currentFreq);
    smoothedFreq += (target - smoothedFreq) * freqSmoothCoeff;
    return smoothedFreq;
}

float AudioAnalyzer::analyzeStereoCorrelation (float currentStereoCorrelation)
{
    const auto target = juce::jlimit (-1.0f, 1.0f, currentStereoCorrelation);
    smoothedStereoCorrelation += (target - smoothedStereoCorrelation) * stereoCorrelationSmoothCoeff;
    return smoothedStereoCorrelation;
}