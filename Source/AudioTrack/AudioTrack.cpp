#include "AudioTrack.h"

AudioTrack::AudioTrack (std::unique_ptr<juce::AudioFormatReader> reader, const juce::String& trackName):
bubble (bubbleState)
{
    bubbleState.setName (juce::File (trackName).getFileNameWithoutExtension());

    /////////////////////////////////////////////////////////////////////
    // here I am setting a random color to the connected bubble /////////
    // maybe would like to change it to thed track type /////////////////
    // (drums/vocals/guitar... all will have fixed color) ///////////////
    /////////////////////////////////////////////////////////////////////
    bubbleState.setColour (juce::Colour::fromHSV (
        juce::Random::getSystemRandom().nextFloat(),
        0.75f,
        0.95f,
        1.0f
    )
    /////////////////////////////////////////////////////////////////////
);

    const auto fileSampleRate = reader->sampleRate;
    readerSource = std::make_unique<juce::AudioFormatReaderSource> (reader.release(), true);
    transportSource.setSource (readerSource.get(), 0, nullptr, fileSampleRate);
}

void AudioTrack::prepareToPlay (int samplesPerBlockExpected, double sampleRate)
{
    currentSampleRate = sampleRate;
    transportSource.prepareToPlay (samplesPerBlockExpected, sampleRate);
}

void AudioTrack::getNextAudioBlock (const juce::AudioSourceChannelInfo& bufferToFill)
{
    transportSource.getNextAudioBlock (bufferToFill);
    analyzeBuffer (bufferToFill);
}

void AudioTrack::releaseResources()
{
    transportSource.releaseResources();
}

void AudioTrack::start()
{
    transportSource.start();
}

void AudioTrack::loopIfFinished()
{
    if (transportSource.hasStreamFinished())
    {
        transportSource.setPosition (0.0);
        transportSource.start();
    }
}

BubbleComponent& AudioTrack::getBubble()
{
    return bubble;
}

float AudioTrack::getCurrentLevel() const
{
    return currentLevel.load();
}

float AudioTrack::getCurrentPan() const
{
    return currentPan.load();
}

float AudioTrack::getCurrentFreq() const
{
    return currentFreq.load();
}

float AudioTrack::getCurrentStereoWidth() const {
    return currentStereoWidth.load();
}
float AudioTrack::getCurrentStereoCorrelation() const {
    return currentStereoCorrelation.load();
}


void AudioTrack::analyzeBuffer (const juce::AudioSourceChannelInfo& bufferToFill)
{

    // calculate currentLevel
    float peakRms = 0.0f;

    for (int channel = 0; channel < bufferToFill.buffer->getNumChannels(); ++channel)
    {
        const auto rms = bufferToFill.buffer->getRMSLevel (
            channel,
            bufferToFill.startSample,
            bufferToFill.numSamples);

        peakRms = juce::jmax (peakRms, rms);
    }
    currentLevel.store (peakRms);


    // calculate stereo properties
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

        currentPan.store (sum > 0.0f ? (rightRms - leftRms) / sum : 0.0f);

        // calculate currentStereoWidth
        const auto minSide = juce::jmin (leftRms, rightRms);
        const auto maxSide = juce::jmax (leftRms, rightRms);

        currentStereoWidth.store (maxSide > 0.0f ? minSide / maxSide : 0.0f);

        // calculate stereoCorrelation
        const auto* leftChannel = bufferToFill.buffer->getReadPointer (0, bufferToFill.startSample);
        const auto* rightChannel = bufferToFill.buffer->getReadPointer (1, bufferToFill.startSample);

        float leftEnergy = 0.0f;
        float rightEnergy = 0.0f;
        float crossEnergy = 0.0f;

        for (int i = 0; i < bufferToFill.numSamples; ++i)
        {
            const auto left = leftChannel[i];
            const auto right = rightChannel[i];

            leftEnergy += left * left;
            rightEnergy += right * right;
            crossEnergy += left * right;
        }

        const auto denominator = std::sqrt (leftEnergy * rightEnergy);

        const auto correlation = denominator > 0.0f
            ? crossEnergy / denominator
            : 0.0f;

        currentStereoCorrelation.store (juce::jlimit (-1.0f, 1.0f, correlation));
    }
    else
    {
        currentPan.store (0.0f);
        currentStereoWidth.store (0.0f);
        currentStereoCorrelation.store (1.0f);
    }

    int zeroCrossings = 0;

    const auto* leftChannel = bufferToFill.buffer->getReadPointer (
        0,
        bufferToFill.startSample);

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

    const auto frequency =
        static_cast<float> (zeroCrossings * currentSampleRate / (2.0 * bufferToFill.numSamples));

    currentFreq.store (frequency);
}