#pragma once

#include "PreAnalysis.h"

class DrumsPreAnalysis : public PreAnalysis
{
public:
    DrumsPreAnalysis() = default;

    TrackLayout analyze (juce::AudioFormatReader& reader) override;
};