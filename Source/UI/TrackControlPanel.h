#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include "TrackStrip.h"

class TrackControlPanel : public juce::Component
{
public:
    TrackControlPanel() = default;

    void addTrack (AudioTrack& track);

    void resized() override;

private:
    std::vector<std::unique_ptr<TrackStrip>> strips;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (TrackControlPanel)
};
