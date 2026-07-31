#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include "../AudioTrack/AudioTrack.h"
#include "GlassButtonLookAndFeel.h"

/**
 * The strip of controls belonging to one track -- currently just a mute
 * button (not yet wired up), with room to grow into everything else that
 * can be done to a track (visibility, volume, a timeline lane, etc.).
 * Holds a direct reference to the AudioTrack it represents, valid for the
 * strip's whole lifetime since tracks are never removed once loaded.
 */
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
