#include "TrackStrip.h"

TrackStrip::TrackStrip (AudioTrack& trackToControl)
    : track (trackToControl), muteButton (trackToControl.getName())
{
    muteButton.setClickingTogglesState (true);
    muteButton.setColour (juce::TextButton::buttonColourId, juce::Colours::grey.withAlpha (0.7f));
    muteButton.setColour (juce::TextButton::buttonOnColourId, juce::Colours::red);
    muteButton.onClick = [this] { track.setMuted (muteButton.getToggleState()); };

    addAndMakeVisible (muteButton);
}

void TrackStrip::resized()
{
    muteButton.setBounds (getLocalBounds().reduced (4));
}
