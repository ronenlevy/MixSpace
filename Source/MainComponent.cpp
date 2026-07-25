#include "MainComponent.h"
#include "Constants/FileNames.h"
#include "Constants/DefaultValues.h"

/**
 * @class MainComponent
 * @brief Main coordinator of the MixSpace application.
 *
 * Inherits from juce::AudioAppComponent and serves as the central controller
 * that connects the audio engine with the visualization layer.
 *
 * Responsibilities:
 * - Load audio files and create AudioTrack objects.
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
 *
 * Those responsibilities belong to:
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
MainComponent::MainComponent (const juce::String& folderName)
{
    setSize(Window::defaultWidth, Window::defaultHeight);
    loadNcaBackground();

    addAndMakeVisible (trackControlPanel);

    formatManager.registerBasicFormats();

    if (folderName.isNotEmpty())
    {
        loadSeparatedStemsFromFolder (folderName);
    }
    else
    {

        // this is a place to add specific files to work on if there is no song to separate
        // in the future there needs to be a way to choose a folder and work on everything that is on it.
        loadWavFileByName (FileNames::DemoAudio1111);
        loadWavFileByName (FileNames::DemoAudio2222);
        loadWavFileByName (FileNames::DemoAudio3333);
        loadWavFileByName (FileNames::DemoAudio4444);
        loadWavFileByName (FileNames::DemoAudio5555);
        loadWavFileByName (FileNames::DemoAudio6666);
    }

    setAudioChannels(0, 2);
    // this func triggers the timer Callback 30 in 1 second
    startTimerHz(50);
}

MainComponent::~MainComponent()
{
    stopTimer();
    mixerSource.removeAllInputs();
    shutdownAudio();
}

//==============================================================================
juce::File MainComponent::findFileByName (const juce::String& fileName) const
{
    if (separatedStemsFolder.isDirectory())
    {
        auto file = separatedStemsFolder.getChildFile (fileName);

        if (file.existsAsFile())
            return file;
    }

    const auto candidateDirs = {
        juce::File::getCurrentWorkingDirectory(),
        juce::File::getSpecialLocation (juce::File::currentExecutableFile).getParentDirectory()
    };

    for (const auto& dir : candidateDirs)
    {
        auto file = dir.getChildFile (fileName);

        if (file.existsAsFile())
            return file;
    }

    return {};
}

juce::File MainComponent::findOutputStemsFolder (const juce::String& folderName) const
{
    const auto candidateDirs = {
        juce::File::getCurrentWorkingDirectory(),
        juce::File::getSpecialLocation (juce::File::currentExecutableFile).getParentDirectory()
    };

    for (const auto& dir : candidateDirs)
    {
        auto folder = dir.getChildFile ("OutputStems").getChildFile (folderName);

        if (folder.isDirectory())
            return folder;
    }

    return {};
}

void MainComponent::loadWavFileByName (const juce::String& fileName)
{
    // Find the requested audio file on disk.
    const auto file = findFileByName (fileName);

    // Stop loading if the file does not exist.
    if (! file.existsAsFile())
    {
        juce::Logger::writeToLog ("No file found.");
        return;
    }

    // Create a reader that can decode the audio file.
    std::unique_ptr<juce::AudioFormatReader> reader (
        formatManager.createReaderFor (file));

    // Stop if the file format is unsupported.
    if (reader == nullptr)
        return;

    // Create a new AudioTrack that owns the playback and analysis logic.
    auto track = std::make_unique<AudioTrack> (std::move (reader), fileName);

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

void MainComponent::loadSeparatedStemsFromFolder (const juce::String& folderName)
{
    const auto stemsFolder = findOutputStemsFolder (folderName);

    if (! stemsFolder.isDirectory())
    {
        juce::Logger::writeToLog ("No OutputStems folder found for '" + folderName + "'.");
        return;
    }

    // Loaded via findFileByName, which checks this folder first.
    separatedStemsFolder = stemsFolder;

    for (const auto& file : stemsFolder.findChildFiles (juce::File::findFiles, false, "*.wav"))
        loadWavFileByName (file.getFileName());
}

void MainComponent::loadNcaBackground()
{
    const auto modelFile = findFileByName (FileNames::ncaModel);

    if (! modelFile.existsAsFile())
    {
        juce::Logger::writeToLog ("NCA model not found; falling back to a flat background fill.");
        return;
    }

    try
    {
        ncaEngine = std::make_unique<NcaEngine> (modelFile, DefaultNca::gridSize);
    }
    catch (const std::exception& e)
    {
        juce::Logger::writeToLog ("Failed to load NCA model: " + juce::String (e.what()));
        ncaEngine.reset();
    }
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
    for (auto& track : tracks)
    {
        track->loopIfFinished();

        for (auto& bubble : track->getBubbles())
        {
            bubble->updateSizeByVolume (track->getCurrentLevel());
            bubble->updatePanning (track->getCurrentPan());
            bubble->updateFrequency (track->getCurrentFreq());

            bubble->updatePositionByPanning (getLocalBounds());
            bubble->updatePositionByFrequency (getLocalBounds());
            bubble->updateStereoCorrelation (track->getCurrentStereoCorrelation());

            bubble->repaint();
        }
    }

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
    trackControlPanel.setBounds (getLocalBounds().removeFromBottom (Window::toolbarHeight));

    for (auto& track : tracks)
    {
        for (auto& bubble : track->getBubbles())
        {
            bubble->updatePositionByPanning (getLocalBounds());
            bubble->updatePositionByFrequency (getLocalBounds());
        }
    }
}
