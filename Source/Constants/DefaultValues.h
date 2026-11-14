#pragma once

namespace Window
{
    inline constexpr auto defaultWidth = 1200;
    inline constexpr auto defaultHeight = 1200;
    inline constexpr auto toolbarHeight = 40;
}

namespace DefaultMonitor {
    inline constexpr auto width = 105;
    inline constexpr auto height = 150;
    inline constexpr auto horizontalMargin = 50;
    inline constexpr auto topMargin = 50;
}

namespace DefaultBubble {
    inline constexpr auto silenceThresholdVisibility = 0.01f;
}

namespace DefaultNca {
    inline constexpr auto gridSize = 256;
    inline constexpr auto stepsPerFrame = 1;
    inline constexpr auto baselineSpeed = 0.4f;
}

namespace DefaultAudio {
    // Valid range for crest factor (peak / RMS) -- a sine-like, uncompressed
    // sustained signal sits near 1; sharp transients (a snare hit) can reach
    // several times their own RMS. Shared by every stage that touches crest
    // factor (raw computation, smoothing, storage, and depth ranking) so
    // retuning it can't drift out of sync between them.
    inline constexpr auto crestFactorMin = 1.0f;
    inline constexpr auto crestFactorMax = 6.0f;
}