#include "BubbleDepthPresenter.h"
#include <algorithm>
#include <numeric>

bool BubbleDepthPresenter::apply (const std::vector<BubbleComponent*>& bubbles)
{
    std::vector<DepthCue> depthCues;
    depthCues.reserve (bubbles.size());

    for (auto* bubble : bubbles)
        depthCues.push_back (bubble->currentDepthCue());

    const auto forwardness = depthRanker.computeForwardness (depthCues);

    std::vector<size_t> paintOrder (bubbles.size());
    std::iota (paintOrder.begin(), paintOrder.end(), (size_t) 0);
    std::sort (paintOrder.begin(), paintOrder.end(), [&forwardness] (size_t a, size_t b)
    {
        return forwardness[a].rankOrder < forwardness[b].rankOrder;
    });

    for (auto index : paintOrder)
        bubbles[index]->updateForwardness (forwardness[index].visualForwardness);

    std::vector<BubbleComponent*> newPaintOrder;
    newPaintOrder.reserve (paintOrder.size());
    for (auto index : paintOrder)
        newPaintOrder.push_back (bubbles[index]);

    // Reordering z-order (toFront()) is real work on components this large,
    // and near-tied forwardness scores can otherwise flip order every frame
    // even with smoothing on the score itself -- so only touch z-order when
    // the order actually changed, not on every tick regardless.
    if (newPaintOrder == lastPaintOrder)
        return false;

    for (auto* bubble : newPaintOrder)
        bubble->toFront (false);

    lastPaintOrder = std::move (newPaintOrder);
    return true;
}
