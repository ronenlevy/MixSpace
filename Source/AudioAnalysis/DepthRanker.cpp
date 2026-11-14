#include "DepthRanker.h"
#include <cmath>
#include <numeric>

float DepthRanker::rawScore (const DepthCue& cue) const
{
    const auto normalizedCrest = juce::jmap (
        juce::jlimit (DefaultAudio::crestFactorMin, DefaultAudio::crestFactorMax, cue.crestFactor),
        DefaultAudio::crestFactorMin, DefaultAudio::crestFactorMax, 0.0f, 1.0f);

    const auto octavesFromPresence = std::abs (std::log2 (
        juce::jmax (20.0f, cue.frequencyHz) / presenceCentreHz));
    const auto presenceTerm = juce::jlimit (0.0f, 1.0f, 1.0f - octavesFromPresence / presenceWidthOctaves);

    return volumeWeight * juce::jlimit (0.0f, 1.0f, cue.volume)
         + crestWeight * normalizedCrest
         + presenceWeight * presenceTerm;
}

std::vector<DepthRankResult> DepthRanker::computeForwardness (const std::vector<DepthCue>& cues)
{
    if (cues.empty())
        return {};

    if (smoothedVisual.size() != cues.size())
    {
        smoothedVisual.assign (cues.size(), 0.5f);
        smoothedOrder.assign (cues.size(), 0.5f);
    }

    std::vector<float> raw (cues.size());

    for (size_t i = 0; i < cues.size(); ++i)
        raw[i] = rawScore (cues[i]);

    const auto mean = std::accumulate (raw.begin(), raw.end(), 0.0f) / (float) raw.size();
    std::vector<DepthRankResult> result (cues.size());

    for (size_t i = 0; i < cues.size(); ++i)
    {
        const auto target = juce::jlimit (0.0f, 1.0f, 0.5f + (raw[i] - mean) * scoreSensitivity);

        smoothedVisual[i] += (target - smoothedVisual[i]) * visualSmoothCoeff;
        smoothedOrder[i] += (target - smoothedOrder[i]) * rankOrderSmoothCoeff;

        result[i] = { smoothedVisual[i], smoothedOrder[i] };
    }

    return result;
}
