#pragma once
#include <vector>
#include "BubbleComponent.h"
#include "../AudioAnalysis/DepthRanker.h"

// Applies DepthRanker's front-to-back ranking to a frame's active bubbles:
// writes the resulting forwardness onto each bubble's state, and reorders
// z-order so more "forward" bubbles paint on top and actually occlude what's
// behind them. Kept separate from MainComponent (a coordinator, not a place
// for bubble rendering/animation logic) and from DepthRanker (which only
// computes the ranking -- it has no idea what a BubbleComponent or z-order
// even is).
class BubbleDepthPresenter
{
public:
    // Ranks the given bubbles by their current depth cue, updates each
    // bubble's forwardness, and reorders them front-to-back in z-order.
    // Returns true if z-order actually changed this call, so the caller
    // knows to re-raise anything that needs to stay above the bubbles.
    bool apply (const std::vector<BubbleComponent*>& bubbles);

private:
    DepthRanker depthRanker;
    std::vector<BubbleComponent*> lastPaintOrder;
};
