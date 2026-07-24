#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include "TrackStrip.h"

/**
 * Owns the per-track strips shown along the top of the app. MainComponent
 * adds one track at a time as they're loaded; this panel owns the
 * resulting strips and lays them out left to right.
 */
class TrackControlPanel : public juce::Component
{
public:
    TrackControlPanel() = default;

    void addTrack (AudioTrack& track);

    void resized() override;

private:
    static constexpr int stripWidth = 100;

    std::vector<std::unique_ptr<TrackStrip>> strips;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (TrackControlPanel)
};
