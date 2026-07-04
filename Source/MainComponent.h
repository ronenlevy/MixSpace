#pragma once

#include <juce_audio_utils/juce_audio_utils.h>
#include <juce_gui_basics/juce_gui_basics.h>
#include "UI/BubbleComponent.h"

//==============================================================================
class MainComponent final : public juce::AudioAppComponent,
                             private juce::Timer
{
public:
    MainComponent();
    ~MainComponent() override;

    //==============================================================================
    void paint (juce::Graphics&) override;
    void resized() override;

    //==============================================================================
    void prepareToPlay (int samplesPerBlockExpected, double sampleRate) override;
    void getNextAudioBlock (const juce::AudioSourceChannelInfo& bufferToFill) override;
    void releaseResources() override;

private:
    //==============================================================================
    juce::File findFileByName (const juce::String& pattern) const;
    void loadWavFileByName(const juce::String& fileName);
    void loadBackgroundImage();
    void timerCallback() override;

    //==============================================================================
    juce::AudioFormatManager formatManager;
    std::unique_ptr<juce::AudioFormatReaderSource> readerSource;
    juce::AudioTransportSource transportSource;

    std::atomic<float> currentLevel { 0.0f };
    std::atomic<float> currentPan { 0.0f };
    std::atomic<float> currentFreq { 0.0f };
    double currentSampleRate { 44100.0 };

    float smoothedLevel = 0.0f;

    juce::Image backgroundImage;

    BubbleState initialBubbleState;
    BubbleComponent testBubble;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MainComponent)
};
