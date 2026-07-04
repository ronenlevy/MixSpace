#include "MainComponent.h"
#include "Constants/FileNames.h"
#include "Constants/DefaultValues.h"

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

    // this func triggerד the timerלCallback 30 in 1 second
    startTimerHz(50);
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
    currentSampleRate = sampleRate;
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

    ////////////////////////////////////////////////////
    ////////// Calculate rms for current level /////////
    ////////////////////////////////////////////////////
    float peakRms = 0.0f;
    for (int channel = 0; channel < bufferToFill.buffer->getNumChannels(); ++channel)
    {
        const auto rms = bufferToFill.buffer->getRMSLevel (channel, bufferToFill.startSample, bufferToFill.numSamples);
        peakRms = juce::jmax (peakRms, rms);
    }
    currentLevel.store (peakRms);
    ////////////////////////////////////////////////////
    ////////////////////////////////////////////////////




    /////////////////////////////////////////
    ////////// Calculate stereo pan /////////
    /////////////////////////////////////////
    if (bufferToFill.buffer->getNumChannels() >= 2)
    {
        const auto leftRms = bufferToFill.buffer->getRMSLevel (
            0,
            bufferToFill.startSample,
            bufferToFill.numSamples);

        const auto rightRms = bufferToFill.buffer->getRMSLevel (
            1,
            bufferToFill.startSample,
            bufferToFill.numSamples);

        const auto sum = leftRms + rightRms;

        if (sum > 0.0f)
        {
            const auto pan = (rightRms - leftRms) / sum;
            currentPan.store (pan);
        }
        else
        {
            currentPan.store (0.0f);
        }
    }
    else
    {
        // Mono signal
        currentPan.store (0.0f);
    }
    /////////////////////////////////////////
    /////////////////////////////////////////


    /////////////////////////////////////////
    ////////// Calculate frequency /////////
    /////////////////////////////////////////
    int zeroCrossings = 0;

    const auto* leftChannel = bufferToFill.buffer->getReadPointer (0, bufferToFill.startSample);

    for (int i = 1; i < bufferToFill.numSamples; ++i)
    {
        const auto previous = leftChannel[i - 1];
        const auto current = leftChannel[i];

        if ((previous < 0.0f && current >= 0.0f) ||
            (previous >= 0.0f && current < 0.0f))
        {
            ++zeroCrossings;
        }
    }

    const auto frequency = static_cast<float> (zeroCrossings * currentSampleRate / (2.0 * bufferToFill.numSamples));
    currentFreq.store (frequency);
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
        currentLevel.store (0.0f);
        currentPan.store (0.0f);
        currentFreq.store (0.0f);
        transportSource.start();
    }

    testBubble.updateSizeByVolume (currentLevel.load());
    testBubble.updatePanning (currentPan.load());
    testBubble.updateFrequency (currentFreq.load());

    testBubble.updatePositionByPanning (getLocalBounds());
    testBubble.updatePositionByFrequency (getLocalBounds());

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
    testBubble.updatePositionByPanning (getLocalBounds());
}
