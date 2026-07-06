#pragma once

#include <juce_audio_formats/juce_audio_formats.h>
#include "Layouts/TrackLayout.h"

class PreAnalysis
{
public:
    virtual ~PreAnalysis() = default;

    virtual TrackLayout analyze (juce::AudioFormatReader& reader)
    {
        juce::ignoreUnused (reader);

        TrackLayout layout;
        layout.bubbles.push_back ({ "Full Range", 20.0f, 20000.0f });

        return layout;
    }
};