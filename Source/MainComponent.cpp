#include "MainComponent.h"
#include "Constants/FileNames.h"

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
    setSize(900, 600);
    loadBackgroundImage();

    BubbleState state;
    testBubble.setState(state);

    addAndMakeVisible(testBubble);

    formatManager.registerBasicFormats();
    loadFirstWavFileFound();

    setAudioChannels(0, 2);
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

void MainComponent::loadFirstWavFileFound()
{
    const auto wavFile = findFileByName ("test.wav");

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
        transportSource.start();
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
    //check if the the wav file is done
    if (readerSource != nullptr && transportSource.hasStreamFinished())
    {
        transportSource.setPosition (0.0);
        transportSource.start();
    }

    const auto target = juce::jlimit (0.0f, 1.0f, currentLevel.load() * levelGain);
    const auto coeff = target > smoothedLevel ? attackCoeff : releaseCoeff;
    smoothedLevel += (target - smoothedLevel) * coeff;

    testBubble.state.setName("Guitar");
    testBubble.state.setColour (juce::Colours::orange);
    testBubble.state.setActivity (1.0f);
    testBubble.state.setConfidence (0.50f);
    testBubble.state.setVolume (smoothedLevel);
    testBubble.state.setIsVisible (smoothedLevel > silenceThreshold);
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
