#pragma once
#include <vector>
#include <juce_core/juce_core.h>

// One frame's worth of already-smoothed, per-track signal that's relevant to
// front-to-back depth. DepthRanker only compares tracks against each other --
// it doesn't do its own per-signal smoothing, that's AudioAnalyzer's job.
struct DepthCue
{
    float volume = 0.0f;
    float crestFactor = 1.0f;
    float frequencyHz = 200.0f;
};

// One track's ranking result -- two speeds for two different jobs. A sharp
// transient (a snare crack) only lasts a fraction of a second, so the value
// driving how forward a bubble *looks* needs to keep up with that; but
// reordering z-order is real, comparatively expensive work, and near-tied
// scores flipping order every frame reads as lag/flicker -- so what decides
// paint order stays slow and stable on purpose.
struct DepthRankResult
{
    float visualForwardness = 0.5f;
    float rankOrder = 0.5f;
};

// Ranks the currently active bubbles by how "in front" each one reads in the
// mix, relative to the others -- not an absolute physical distance, which
// isn't recoverable from stems alone. Louder, sharper-transient elements
// read as more forward; quieter, softer-attack elements read as further back.
class DepthRanker
{
public:
    // Returns one result per input cue, in the same order as given. Smoothed
    // internally (indexed by position), at two different rates -- see
    // DepthRankResult.
    std::vector<DepthRankResult> computeForwardness (const std::vector<DepthCue>& cues);

private:
    float rawScore (const DepthCue& cue) const;

    std::vector<float> smoothedVisual;
    std::vector<float> smoothedOrder;

    static constexpr float crestFactorMin = 1.0f;
    static constexpr float crestFactorMax = 6.0f;

    // Presence-band emphasis: standard mixing-engineering territory (roughly
    // 2-5kHz) where elements are heard as "forward"/up-front -- boosting or
    // cutting there is the classic way an engineer pulls something toward or
    // pushes it away from the listener. Modelled as a bell curve in log-
    // frequency space centred on presenceCentreHz.
    static constexpr float presenceCentreHz = 3000.0f;
    static constexpr float presenceWidthOctaves = 1.6f;

    // Stereo correlation was tried as a third ("dry/wet") cue and dropped --
    // it rewards narrow/mono sources as "forward", but bass is typically
    // mixed near-mono for phase reasons unrelated to depth, and vocals often
    // get width from doubling/reverb despite being the most forward element
    // in the mix. The confound actively worked against exactly the cases
    // this is meant to get right.
    static constexpr float volumeWeight = 0.45f;
    static constexpr float crestWeight = 0.35f;
    static constexpr float presenceWeight = 0.20f;

    // How strongly a track's raw score has to deviate from the current
    // set's average before it reaches the full 0/1 extreme -- keeping this
    // fixed (rather than always stretching the loudest/quietest of whatever
    // happens to be playing to fill the full range) means tracks that are
    // genuinely close in level/character stay visually close instead of
    // being pushed to opposite extremes just for being marginally louder.
    static constexpr float scoreSensitivity = 1.8f;

    // Fast: how quickly a bubble's visual forwardness (opacity/rim) reacts --
    // fast enough that a sharp transient actually registers instead of being
    // averaged away before it can move the value.
    static constexpr float visualSmoothCoeff = 0.35f;

    // Slow: how quickly the z-order decision itself moves. Deliberately much
    // slower than the per-signal smoothing upstream, so near-tied scores
    // don't flip paint order every frame.
    static constexpr float rankOrderSmoothCoeff = 0.06f;
};
