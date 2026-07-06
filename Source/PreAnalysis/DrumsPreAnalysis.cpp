#include "DrumsPreAnalysis.h"

TrackLayout DrumsPreAnalysis::analyze (juce::AudioFormatReader& reader)
{
    juce::ignoreUnused (reader);

    TrackLayout layout;

    layout.bubbles.push_back ({ "Kick", 20.0f, 200.0f });
    layout.bubbles.push_back ({ "High Drums", 2000.0f, 12000.0f });

    return layout;
}