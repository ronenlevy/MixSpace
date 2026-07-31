#include "TrackStrip.h"

TrackStrip::TrackStrip (AudioTrack& trackToControl)
    : track (trackToControl), muteButton (trackToControl.getName())
{
    setLookAndFeel (&lookAndFeel);

    muteButton.setClickingTogglesState (true);
    muteButton.setColour (juce::TextButton::buttonColourId, juce::Colour (0xff1c2530));
    muteButton.setColour (juce::TextButton::buttonOnColourId, juce::Colours::red);
    muteButton.setColour (juce::TextButton::textColourOffId, juce::Colours::white);
    muteButton.setColour (juce::TextButton::textColourOnId, juce::Colours::white);
    muteButton.onClick = [this] { track.setMuted (muteButton.getToggleState()); };

    addAndMakeVisible (muteButton);
}

TrackStrip::~TrackStrip()
{
    setLookAndFeel (nullptr);
}

void TrackStrip::resized()
{
    muteButton.setBounds (getLocalBounds().reduced (4));
}
