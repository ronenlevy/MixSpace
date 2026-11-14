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
    inline constexpr auto crestFactorMin = 1.0f;
    inline constexpr auto crestFactorMax = 6.0f;
}