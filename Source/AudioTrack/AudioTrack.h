#pragma once

#include <juce_audio_utils/juce_audio_utils.h>
#include <juce_gui_basics/juce_gui_basics.h>
#include "../UI/BubbleComponent.h"
#include "../Models/BubbleState.h"

class AudioTrack : public juce::AudioSource
{
public:
    AudioTrack (std::unique_ptr<juce::AudioFormatReader> reader,
                const juce::String& trackName);

    ~AudioTrack() override = default;

    void prepareToPlay (int samplesPerBlockExpected, double sampleRate) override;
    void getNextAudioBlock (const juce::AudioSourceChannelInfo& bufferToFill) override;
    void releaseResources() override;

    void start();
    void loopIfFinished();

    // BubbleComponent& getBubble();
    std::vector<std::unique_ptr<BubbleComponent>>& getBubbles();

    float getCurrentLevel() const;
    float getCurrentPan() const;
    float getCurrentFreq() const;
    float getCurrentStereoWidth() const;
    float getCurrentStereoCorrelation() const;

private:
    void analyzeBuffer (const juce::AudioSourceChannelInfo& bufferToFill);

    std::unique_ptr<juce::AudioFormatReaderSource> readerSource;
    juce::AudioTransportSource transportSource;

    std::atomic<float> currentLevel { 0.0f };
    std::atomic<float> currentPan { 0.0f };
    std::atomic<float> currentFreq { 0.0f };
    std::atomic<float> currentStereoWidth { 0.0f };
    std::atomic<float> currentStereoCorrelation { 0.0f };


    double currentSampleRate { 44100.0 };

    // BubbleState bubbleState;
    // BubbleComponent bubble;


    std::vector<std::unique_ptr<BubbleState>> bubbleStates;
    std::vector<std::unique_ptr<BubbleComponent>> bubbles;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (AudioTrack)
};