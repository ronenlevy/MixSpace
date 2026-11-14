#include "MainComponent.h"
#include "Constants/DefaultValues.h"

/**
 * @class MainComponent
 * @brief Main coordinator of the MixSpace application.
 *
 * Inherits from juce::AudioAppComponent and serves as the central controller
 * that connects the audio engine with the visualization layer.
 *
 * Receives an already-loaded NCA engine and an already-resolved list of stem
 * files from AppRoot -- it never searches the filesystem itself, only runs
 * with whatever it's handed.
 *
 * Responsibilities:
 * - Create AudioTrack objects from the given stem files.
 * - Register tracks in the audio mixer.
 * - Receive audio callbacks from JUCE.
 * - Forward mixed audio to the output device.
 * - Update the visualization periodically using a timer.
 * - Draw the application background.
 *
 * MainComponent should coordinate the system, not implement the internal logic
 * of audio processing or visualization.
 *
 * The following logic should NOT be implemented here:
 * - DSP algorithms.
 * - Audio feature extraction.
 * - Bubble rendering logic.
 * - Bubble animation logic.
 * - Instrument-specific analysis.
 * - Track-specific visualization behavior.
 * - Filesystem lookup (that's AppRoot's job).
 *
 * Those responsibilities belong to:
 * - AppRoot          : resolving files/folders and loading the NCA engine.
 * - AudioTrack       : playback and per-track analysis.
 * - AudioAnalyzer    : smoothing and signal analysis.
 * - BubbleComponent  : rendering and visual behavior.
 * - BubbleState      : visual state of each bubble.
 *
 * Future goal:
 * MainComponent should remain mostly a coordinator. As the project grows,
 * adding new track types or visualization behaviors should require little or
 * no modification to this class.
 */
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
    // this func triggers the timer Callback 50 in 1 second
    startTimerHz(50);
}

MainComponent::~MainComponent()
{
    stopTimer();
    mixerSource.removeAllInputs();
    shutdownAudio();
}

//==============================================================================
void MainComponent::loadWavFile (const juce::File& file)
{
    // Create a reader that can decode the audio file.
    std::unique_ptr<juce::AudioFormatReader> reader (
        formatManager.createReaderFor (file));

    // Stop if the file format is unsupported.
    if (reader == nullptr)
        return;

    // Create a new AudioTrack that owns the playback and analysis logic.
    // Colour index is this track's position in load order, so colours are
    // assigned from the fixed palette in a stable, predictable sequence.
    auto track = std::make_unique<AudioTrack> (std::move (reader), file.getFileName(), (int) tracks.size());

    // Add the track's bubble to the UI.
    for (auto& bubble : track->getBubbles())
        addAndMakeVisible (*bubble);

    // Keep the toolbar clickable -- newly added bubbles would otherwise sit
    // on top of it in z-order and steal clicks meant for its buttons.
    trackControlPanel.toFront (false);

    // Register the track as an input of the global audio mixer.
    mixerSource.addInputSource (track.get(), false);

    // Start playback immediately.
    track->start();

    // Add this track's controls (currently just mute) to the toolbar.
    trackControlPanel.addTrack (*track);

    // Store ownership of the track for the application's lifetime.
    tracks.push_back (std::move (track));
}

//==============================================================================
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
    // transportSource.releaseResources();
    mixerSource.releaseResources();
}

//==============================================================================
void MainComponent::timerCallback()
{
    // remember - there might be more than of bubble for a track in the future so we update
    // for every track - for every bubble in a track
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

    // Ranks the bubbles front-to-back and reorders their z-order so the most
    // "forward" ones paint on top, actually occluding what's behind them --
    // if that reordering happened, the toolbar needs to be re-raised above
    // the bubbles again to stay clickable.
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
//==============================================================================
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
