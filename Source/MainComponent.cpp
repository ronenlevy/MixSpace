#include "MainComponent.h"
#include "Constants/DefaultValues.h"

MainComponent::MainComponent (std::unique_ptr<NcaEngine> ncaEngineToUse, std::vector<juce::File> stemFiles)
    : ncaEngine (std::move (ncaEngineToUse))
{
    setOpaque (true);

    addAndMakeVisible (leftMonitor);
    addAndMakeVisible (rightMonitor);

    addAndMakeVisible (trackControlPanel);

    formatManager.registerBasicFormats();

    for (const auto& file : stemFiles)
        loadWavFile (file);

    setAudioChannels(0, 2);
    startTimerHz(50);
}

MainComponent::~MainComponent()
{
    stopTimer();
    mixerSource.removeAllInputs();
    shutdownAudio();
}

void MainComponent::loadWavFile (const juce::File& file)
{
    std::unique_ptr<juce::AudioFormatReader> reader (
        formatManager.createReaderFor (file));

    if (reader == nullptr)
        return;

    auto track = std::make_unique<AudioTrack> (std::move (reader), file.getFileName(), (int) tracks.size());

    for (auto& bubble : track->getBubbles())
        addAndMakeVisible (*bubble);

    trackControlPanel.toFront (false);

    mixerSource.addInputSource (track.get(), false);

    track->start();

    trackControlPanel.addTrack (*track);

    tracks.push_back (std::move (track));
}

void MainComponent::prepareToPlay (int samplesPerBlockExpected, double sampleRate)
{
    mixerSource.prepareToPlay (samplesPerBlockExpected, sampleRate);
}

void MainComponent::getNextAudioBlock (const juce::AudioSourceChannelInfo& bufferToFill)
{
    if (tracks.empty())
    {
        bufferToFill.clearActiveBufferRegion();
        return;
    }

    mixerSource.getNextAudioBlock (bufferToFill);
}

void MainComponent::releaseResources()
{
    mixerSource.releaseResources();
}

void MainComponent::timerCallback()
{
    std::vector<BubbleComponent*> allBubbles;

    for (auto& track : tracks)
    {
        track->loopIfFinished();

        for (auto& bubble : track->getBubbles())
        {
            bubble->updateSizeByVolume (track->getCurrentLevel(), track->getCurrentFreq());
            bubble->updatePanning (track->getCurrentPan());
            bubble->updateFrequency (track->getCurrentFreq());
            bubble->updateStereoCorrelation (track->getCurrentStereoCorrelation());
            bubble->updateCrestFactor (track->getCurrentCrestFactor());

            bubble->updatePositionByPanning (getLocalBounds());
            bubble->updatePositionByFrequency (getLocalBounds());

            allBubbles.push_back (bubble.get());
        }
    }

    if (bubbleDepthPresenter.apply (allBubbles))
        trackControlPanel.toFront (false);

    for (auto* bubble : allBubbles)
        bubble->repaint();

    if (ncaEngine != nullptr)
    {
        ncaEngine->advanceFrame();
        repaint();
    }
}

void MainComponent::paint (juce::Graphics& g)
{
    if (ncaEngine != nullptr)
        g.drawImage (ncaEngine->renderToImage(), getLocalBounds().toFloat(), juce::RectanglePlacement::fillDestination);
    else
        g.fillAll (getLookAndFeel().findColour (juce::ResizableWindow::backgroundColourId));
}

void MainComponent::resized()
{
    trackControlPanel.setBounds (getLocalBounds().removeFromTop (Window::toolbarHeight));
    auto monitorRow = getLocalBounds()
        .withTrimmedTop (DefaultMonitor::topMargin)
        .reduced (DefaultMonitor::horizontalMargin, 0)
        .removeFromTop (DefaultMonitor::height);

    leftMonitor.setBounds (monitorRow.removeFromLeft (DefaultMonitor::width));
    rightMonitor.setBounds (monitorRow.removeFromRight (DefaultMonitor::width));

    for (auto& track : tracks)
    {
        for (auto& bubble : track->getBubbles())
        {
            bubble->updatePositionByPanning (getLocalBounds());
            bubble->updatePositionByFrequency (getLocalBounds());
        }
    }
}
