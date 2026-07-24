#pragma once

#include <juce_audio_utils/juce_audio_utils.h>
#include "AudioTrack/AudioTrack.h"
#include "NCAbackground/NcaEngine.h"
#include "UI/TrackControlPanel.h"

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
    void loadNcaBackground();
    void timerCallback() override;

    //==============================================================================
    juce::AudioFormatManager formatManager;
    juce::MixerAudioSource mixerSource;
    std::vector<std::unique_ptr<AudioTrack>> tracks;
    juce::File separatedStemsFolder;

    std::unique_ptr<NcaEngine> ncaEngine;

    TrackControlPanel trackControlPanel;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MainComponent)
};
