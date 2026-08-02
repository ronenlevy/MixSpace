#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include "../Constants/DefaultValues.h"

class BubbleState
{
public:
    BubbleState() = default;
    static constexpr float minRadius = 10.0f;
    static constexpr float maxRadius = 150.0f;

    void setName (juce::String newName)
    {
        name = std::move (newName);
    }
    const juce::String& getName() const { return name; }

    void setVolume (float newVolume)
    {
        volume = juce::jlimit (0.0f, 1.0f, newVolume);
    }

    float getVolume() const
    {
        return volume;
    }

    void setPan (float newPan)
    {
        pan = juce::jlimit (-1.0f, 1.0f, newPan);
    }

    float getPan() const
    {
        return pan;
    }

    float getAlpha() const
    {
        return juce::jlimit (0.0f, 1.0f, activity * confidence);
    }

    float getRadius() const
    {
        return juce::jmap (volume, 0.0f, 1.0f, minRadius, maxRadius);
    }

    void setFrequency (float newFrequency)
    {
        frequency = newFrequency;
    }

    float getFrequency() const
    {
        return frequency;
    }

    void setColour (juce::Colour newColour)
    {
        colour = newColour;
    }

    juce::Colour getColour() const
    {
        return colour;
    }

    void setStereoCorrelation (float newStereoCorrelation)
    {
        stereoCorrelation = juce::jlimit (-1.0f, 1.0f, newStereoCorrelation);
    }

    float getStereoCorrelation() const
    {
        return stereoCorrelation;
    }

    void setCrestFactor (float newCrestFactor)
    {
        crestFactor = juce::jlimit (DefaultAudio::crestFactorMin, DefaultAudio::crestFactorMax, newCrestFactor);
    }

    float getCrestFactor() const
    {
        return crestFactor;
    }

    // Relative front-to-back rank among the currently active bubbles, in
    // [0, 1] -- 1 is the most "forward". Computed across all tracks at once
    // by DepthRanker, so BubbleState just holds the result; it can't compute
    // this itself since it only knows about one track.
    void setForwardness (float newForwardness)
    {
        forwardness = juce::jlimit (0.0f, 1.0f, newForwardness);
    }

    float getForwardness() const
    {
        return forwardness;
    }

private:
    juce::String name = "Bubble";
    juce::Colour colour = juce::Colours::orange;

    float volume = 0.5f;
    float pan = 0.0f;
    float activity = 1.0f;
    float confidence = 1.0f;
    float frequency = 80.0f;
    float stereoCorrelation = 1.0f;
    float crestFactor = 1.0f;
    float forwardness = 0.5f;
};
