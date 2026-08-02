#include "AudioAnalayzer.h"
#include "../Constants/DefaultValues.h"
#include <cmath>

// A-weighting: standard approximation of how loud a given frequency sounds
// to human ears relative to 1kHz (equal-loudness/Fletcher-Munson curve), so
// a quiet bass or treble hit doesn't read as visually "as loud" as an
// equally quiet midrange sound. Clamped so it shapes size directionally
// without ever making a track disappear entirely.
float AudioAnalyzer::loudnessWeightFor (float frequencyHz)
{
    const auto f2 = frequencyHz * frequencyHz;
    const auto numerator = aWeightingPole4 * aWeightingPole4 * f2 * f2;
    const auto denominator = (f2 + aWeightingPole1 * aWeightingPole1)
        * std::sqrt ((f2 + aWeightingPole2 * aWeightingPole2) * (f2 + aWeightingPole3 * aWeightingPole3))
        * (f2 + aWeightingPole4 * aWeightingPole4);

    const auto weightDb = 20.0f * std::log10 (numerator / denominator) + aWeightingReferenceOffsetDb;
    const auto weight = std::pow (10.0f, weightDb / 20.0f);

    return juce::jlimit (loudnessWeightMin, loudnessWeightMax, weight);
}

float AudioAnalyzer::analyzeVolume (float currentLevel, float currentFreq) {
    const auto weight = loudnessWeightFor (juce::jlimit (20.0f, 20000.0f, currentFreq));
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

float AudioAnalyzer::analyzeCrestFactor (float currentCrestFactor)
{
    // Same fast-attack/slow-release shape as analyzeVolume, not the flat
    // smoothing used for stereo correlation -- crest factor is a spiky,
    // transient-driven signal like volume, not a slowly-drifting one like
    // stereo width. Flat smoothing was crushing genuine transient spikes
    // (e.g. a snare hit) almost as fast as they appeared.
    const auto target = juce::jlimit (DefaultAudio::crestFactorMin, DefaultAudio::crestFactorMax, currentCrestFactor);
    const auto coeff = target > smoothedCrestFactor ? attackCoeff : releaseCoeff;
    smoothedCrestFactor += (target - smoothedCrestFactor) * coeff;
    return smoothedCrestFactor;
}