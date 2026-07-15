#pragma once

#include <juce_audio_utils/juce_audio_utils.h>
#include <juce_gui_basics/juce_gui_basics.h>
#include "AudioTrack/AudioTrack.h"

//==============================================================================
class MainComponent final : public juce::AudioAppComponent,
                             private juce::Timer
{
public:
    explicit MainComponent (const juce::String& folderName = {});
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
    juce::File findOutputStemsFolder (const juce::String& folderName) const;
    void loadWavFileByName(const juce::String& fileName);
    void loadSeparatedStemsFromFolder (const juce::String& folderName);
    void loadBackgroundImage();
    void timerCallback() override;

    //==============================================================================
    juce::AudioFormatManager formatManager;
    juce::MixerAudioSource mixerSource;
    std::vector<std::unique_ptr<AudioTrack>> tracks;
    juce::Image backgroundImage;
    juce::File separatedStemsFolder;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MainComponent)
};
