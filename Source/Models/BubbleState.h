#pragma once

#include <cmath>
#include <juce_gui_basics/juce_gui_basics.h>

class BubbleState
{
public:
    BubbleState() = default;

    void setName (juce::String newName)
    {
        name = std::move (newName);
    }
    const juce::String& getName() const { return name; }

    void setVolume (float newVolume)
    {
        volume = juce::jlimit (0.0f, 1.0f, newVolume);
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
        constexpr float minRadius = 10.0f;
        constexpr float maxRadius = 150.0f;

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

    /// Low frequencies read as dark blue, high frequencies as sky blue, blended
    /// logarithmically (matching how pitch is perceived and how the bubble's
    /// own vertical position is mapped from frequency).
    juce::Colour getColour() const
    {
        constexpr float minFreq = 20.0f;
        constexpr float maxFreq = 15000.0f;
        const auto limitedFreq = juce::jlimit (minFreq, maxFreq, frequency);

        const auto t = (std::log (limitedFreq) - std::log (minFreq))
                      / (std::log (maxFreq) - std::log (minFreq));

        return juce::Colours::darkblue.interpolatedWith (juce::Colours::skyblue, t);
    }

    void setStereoCorrelation (float newStereoCorrelation)
    {
        stereoCorrelation = juce::jlimit (-1.0f, 1.0f, newStereoCorrelation);
    }

    float getStereoCorrelation() const
    {
        return stereoCorrelation;
    }

private:
    juce::String name = "Bubble";

    float volume = 0.5f;
    float pan = 0.0f;

    float activity = 1.0f;
    float confidence = 1.0f;

    float frequency { 80.0f };

    float stereoCorrelation { 1.0f };
};
