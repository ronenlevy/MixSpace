#include "AudioTrack.h"

AudioTrack::AudioTrack (std::unique_ptr<juce::AudioFormatReader> reader,
                        const juce::String& trackName)
    : bubble (bubbleState)
{
    bubbleState.setName (trackName);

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

void AudioTrack::analyzeBuffer (const juce::AudioSourceChannelInfo& bufferToFill)
{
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
    }
    else
    {
        currentPan.store (0.0f);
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