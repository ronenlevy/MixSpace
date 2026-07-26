#include "TrackControlPanel.h"

void TrackControlPanel::addTrack (AudioTrack& track)
{
    auto strip = std::make_unique<TrackStrip> (track);
    addAndMakeVisible (*strip);
    strips.push_back (std::move (strip));

    resized();
}

void TrackControlPanel::resized()
{
    if (strips.empty())
        return;

    auto bounds = getLocalBounds();
    const auto stripWidth = bounds.getWidth() / (int) strips.size();

    for (auto& strip : strips)
        strip->setBounds (bounds.removeFromLeft (stripWidth));
}
