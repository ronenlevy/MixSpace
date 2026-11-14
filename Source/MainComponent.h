#pragma once

#include <juce_audio_utils/juce_audio_utils.h>
#include "AudioTrack/AudioTrack.h"
#include "NCAbackground/NcaEngine.h"
#include "UI/TrackControlPanel.h"
#include "UI/BubbleDepthPresenter.h"
#include "UI/StudioMonitorComponent.h"

//==============================================================================
class MainComponent final : public juce::AudioAppComponent,
                             private juce::Timer
{
public:
    MainComponent (std::unique_ptr<NcaEngine> ncaEngineToUse, std::vector<juce::File> stemFiles);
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
    void loadWavFile (const juce::File& file);
    void timerCallback() override;

    //==============================================================================
    juce::AudioFormatManager formatManager;
    juce::MixerAudioSource mixerSource;
    std::vector<std::unique_ptr<AudioTrack>> tracks;

    std::unique_ptr<NcaEngine> ncaEngine;

    BubbleDepthPresenter bubbleDepthPresenter;
    TrackControlPanel trackControlPanel;
    StudioMonitorComponent leftMonitor;
    StudioMonitorComponent rightMonitor;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MainComponent)
};
