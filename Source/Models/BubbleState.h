#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include "../SpatialMapping/FrequencyBands.h"

class BubbleState
{
public:
    BubbleState() = default;

    void setName (juce::String newName) { name = std::move (newName); }
    const juce::String& getName() const { return name; }

    void setVolume (float newVolume) { volume = juce::jlimit (0.0f, 1.0f, newVolume); }
    float getVolume() const { return volume; }

    void setPan (float newPan) { pan = juce::jlimit (-1.0f, 1.0f, newPan); }
    float getPan() const { return pan; }

    void setWidth (float newWidth) { width = juce::jlimit (0.0f, 1.0f, newWidth); }
    float getWidth() const { return width; }

    void setBrightness (float newBrightness) { brightness = juce::jlimit (0.0f, 1.0f, newBrightness); }
    float getBrightness() const { return brightness; }

    void setDepth (float newDepth) { depth = juce::jlimit (0.0f, 1.0f, newDepth); }
    float getDepth() const { return depth; }

    void setActivity (float newActivity) { activity = juce::jlimit (0.0f, 1.0f, newActivity); }
    float getActivity() const { return activity; }

    void setConfidence (float newConfidence) { confidence = juce::jlimit (0.0f, 1.0f, newConfidence); }
    float getConfidence() const { return confidence; }

    void setFrequencyHz (float newFrequencyHz) {frequencyHz = juce::jmax (0.0f, newFrequencyHz);}

    float getFrequencyHz() const {return frequencyHz;}

    int getFrequencyBand() const {return FrequencyBands::getBandForFrequency (frequencyHz);}

    void setColour (juce::Colour newColour) { colour = newColour; }
    juce::Colour getColour() const { return colour; }

    float getAlpha() const { return juce::jlimit (0.0f, 1.0f, activity * confidence);}

    float getRadius() const
    {
        constexpr float minRadius = 10.0f;
        constexpr float maxRadius = 70.0f;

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
    void setStereoWidth (float newStereoWidth)
    {
        stereoWidth = juce::jlimit (0.0f, 1.0f, newStereoWidth);
    }

    float getStereoWidth() const
    {
        return stereoWidth;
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
    float width = 0.5f;
    float brightness = 0.5f;
    float depth = 0.0f;

    // dicids on alfa
    float activity = 1.0f;
    float confidence = 1.0f;
    float frequency { 80.0f };
    float frequencyHz = 1.0f;


    float stereoWidth { 0.0f };
    float stereoCorrelation { 1.0f };

    juce::Colour colour = juce::Colours::orange;
};