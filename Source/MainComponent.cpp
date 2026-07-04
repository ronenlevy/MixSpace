#include "MainComponent.h"
#include "Constants/FileNames.h"
#include "Constants/DefaultValues.h"

//==============================================================================
MainComponent::MainComponent()
{
    setSize(Window::defaultWidth, Window::defaultHeight);
    loadBackgroundImage();

    formatManager.registerBasicFormats();

    // this is a test for tame impala full song
    loadWavFileByName (FileNames::DemoAudio11);
    loadWavFileByName (FileNames::DemoAudio22);
    loadWavFileByName (FileNames::DemoAudio33);
    loadWavFileByName (FileNames::DemoAudio44);
    loadWavFileByName (FileNames::DemoAudio55);
    loadWavFileByName (FileNames::DemoAudio66);
    loadWavFileByName (FileNames::DemoAudio77);


    // this is some none related objects to test
    // loadWavFileByName (FileNames::DemoAudio1);
    // loadWavFileByName (FileNames::DemoAudio2);
    // loadWavFileByName (FileNames::DemoAudio3);
    // loadWavFileByName (FileNames::DemoAudio4);


    // this is dubble to check
    // loadWavFileByName (FileNames::DemoAudio111);
    // loadWavFileByName (FileNames::DemoAudio222);
    // loadWavFileByName (FileNames::DemoAudio333);



    setAudioChannels(0, 2);

    // this func triggerד the timerלCallback 30 in 1 second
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

void MainComponent::loadWavFileByName (const juce::String& fileName)
{
    const auto file = findFileByName (fileName);

    if (! file.existsAsFile())
    {
        juce::Logger::writeToLog ("No file found.");
        return;
    }

    std::unique_ptr<juce::AudioFormatReader> reader (
        formatManager.createReaderFor (file));

    if (reader == nullptr)
        return;

    auto track = std::make_unique<AudioTrack> (std::move (reader), fileName);

    addAndMakeVisible (track->getBubble());

    mixerSource.addInputSource (track.get(), false);

    track->start();

    tracks.push_back (std::move (track));
}

void MainComponent::loadBackgroundImage()
{
    const auto imageFile = findFileByName (FileNames::backgroundImage);

    if (imageFile.existsAsFile())
        backgroundImage = juce::ImageFileFormat::loadFrom (imageFile);
    else
        juce::Logger::writeToLog ("Background image not found.");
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
    for (auto& track : tracks)
    {
        track->loopIfFinished();

        auto& bubble = track->getBubble();

        bubble.updateSizeByVolume (track->getCurrentLevel());
        bubble.updatePanning (track->getCurrentPan());
        bubble.updateFrequency (track->getCurrentFreq());

        bubble.updatePositionByPanning (getLocalBounds());
        bubble.updatePositionByFrequency (getLocalBounds());
        bubble.updateStereoWidth (track->getCurrentStereoWidth());
        bubble.updateStereoCorrelation (track->getCurrentStereoCorrelation());

        bubble.repaint();
    }
}
//==============================================================================
void MainComponent::paint (juce::Graphics& g)
{
    if (backgroundImage.isValid())
        g.drawImage (backgroundImage, getLocalBounds().toFloat(), juce::RectanglePlacement::fillDestination);
    else
        g.fillAll (getLookAndFeel().findColour (juce::ResizableWindow::backgroundColourId));
}

void MainComponent::resized()
{
    for (auto& track : tracks)
    {
        auto& bubble = track->getBubble();

        bubble.updatePositionByPanning (getLocalBounds());
        bubble.updatePositionByFrequency (getLocalBounds());
    }
}
