#include "MainComponent.h"
#include "Constants/FileNames.h"
#include "Constants/DefaultValues.h"

namespace
{
    // RMS levels from a typical wav rarely approach 1.0, so we scale the
    // measured level up before mapping it to the bubble's volume range.
    constexpr float levelGain = 4.0f;
    constexpr float silenceThreshold = 0.01f;
    constexpr float attackCoeff = 0.6f;
    constexpr float releaseCoeff = 0.15f;
}

//==============================================================================
MainComponent::MainComponent() : testBubble (initialBubbleState)
{
    setSize(Window::defaultWidth, Window::defaultHeight);
    loadBackgroundImage();

    // in the future I will need a for loop to all of the wav files
    addAndMakeVisible(testBubble);
    //

    formatManager.registerBasicFormats();
    loadWavFileByName(FileNames::testDemoAudio);

    setAudioChannels(0, 2);

    // this func is calling the timercallback 30 in 1 seconed
    startTimerHz(30);
}

MainComponent::~MainComponent()
{
    stopTimer();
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

void MainComponent::loadWavFileByName(const juce::String& fileName)
{
    const auto wavFile = findFileByName (fileName);

    if (! wavFile.exists())
    {
        juce::Logger::writeToLog ("No .wav file found in the working directory or executable directory.");
        return;
    }

    std::unique_ptr<juce::AudioFormatReader> reader (formatManager.createReaderFor (wavFile));

    if (reader != nullptr)
    {
        const auto sampleRate = reader->sampleRate;
        readerSource = std::make_unique<juce::AudioFormatReaderSource> (reader.release(), true);
        transportSource.setSource (readerSource.get(), 0, nullptr, sampleRate);
        transportSource.start(); // maybe i want to start the paly in a different function
    }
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
    transportSource.prepareToPlay (samplesPerBlockExpected, sampleRate);
}

void MainComponent::getNextAudioBlock (const juce::AudioSourceChannelInfo& bufferToFill)
{
    if (readerSource == nullptr)
    {
        bufferToFill.clearActiveBufferRegion();
        currentLevel.store (0.0f);
        return;
    }

    transportSource.getNextAudioBlock (bufferToFill);

    // calculate the rms to change the current level
    float peakRms = 0.0f;
    for (int channel = 0; channel < bufferToFill.buffer->getNumChannels(); ++channel)
    {
        const auto rms = bufferToFill.buffer->getRMSLevel (channel, bufferToFill.startSample, bufferToFill.numSamples);
        peakRms = juce::jmax (peakRms, rms);
    }
    currentLevel.store (peakRms);
}

void MainComponent::releaseResources()
{
    transportSource.releaseResources();
}

//==============================================================================
void MainComponent::timerCallback()
{
    //check if the wav file is done
    if (readerSource != nullptr && transportSource.hasStreamFinished())
    {
        transportSource.setPosition (0.0);
        transportSource.start();
    }

    testBubble.updateSizeByVolume(currentLevel.load());
    testBubble.repaint();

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
    const int bubbleSize = 160;

    auto centre = getLocalBounds().getCentre();

    testBubble.setBounds (centre.x - bubbleSize / 2,
                          centre.y - bubbleSize / 2,
                          bubbleSize,
                          bubbleSize);
}
