#pragma once

namespace Window
{
    inline constexpr auto defaultWidth = 1200;
    inline constexpr auto defaultHeight = 1200;
    inline constexpr auto toolbarHeight = 40;
}

namespace DefaultBubble {
    inline constexpr auto silenceThresholdVisibility = 0.01f;
}

namespace DefaultNca {
    inline constexpr auto gridSize = 256;
    inline constexpr auto stepsPerFrame = 2;
    inline constexpr auto baselineSpeed = 0.3f;
}