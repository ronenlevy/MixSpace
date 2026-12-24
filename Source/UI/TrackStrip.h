#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include "../AudioTrack/AudioTrack.h"
#include "GlassButtonLookAndFeel.h"

class TrackStrip : public juce::Component
{
public:
    explicit TrackStrip (AudioTrack& trackToControl);
    ~TrackStrip() override;

    void resized() override;

private:
    AudioTrack& track;
    juce::TextButton muteButton;
    GlassButtonLookAndFeel lookAndFeel;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (TrackStrip)
};
