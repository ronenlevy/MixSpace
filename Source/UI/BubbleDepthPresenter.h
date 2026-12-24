#pragma once
#include <vector>
#include "BubbleComponent.h"
#include "../AudioAnalysis/DepthRanker.h"

class BubbleDepthPresenter
{
public:
    bool apply (const std::vector<BubbleComponent*>& bubbles);

private:
    DepthRanker depthRanker;
    std::vector<BubbleComponent*> lastPaintOrder;
};
