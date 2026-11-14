#include "AudioTrack.h"
#include "TrackColourPalette.h"
#include "../Constants/DefaultValues.h"
#include <cmath>

AudioTrack::AudioTrack (std::unique_ptr<juce::AudioFormatReader> reader,
                        const juce::String& trackName,
                        int colourIndex)
{
    const auto cleanTrackName = juce::File (trackName).getFileNameWithoutExtension();

    auto state = std::make_unique<BubbleState>();
    state->setName (cleanTrackName);

    state->setColour (TrackColourPalette::colourFor (colourIndex));

    auto bubble = std::make_unique<BubbleComponent> (*state);

    bubbleStates.push_back (std::move (state));
    bubbles.push_back (std::move (bubble));

    const auto fileSampleRate = reader->sampleRate;
    readerSource = std::make_unique<juce::AudioFormatReaderSource> (reader.release(), true);
    transportSource.setSource (readerSource.get(), 0, nullptr, fileSampleRate);
}

void AudioTrack::prepareToPlay (int samplesPerBlockExpected, double sampleRate)
{
    currentSampleRate = sampleRate;
    transportSource.prepareToPlay (samplesPerBlockExpected, sampleRate);

    /// /////////////////////////////////////////////////////////////////
    fifoIndex = 0;
    nextFFTBlockReady = false;
    /// /////////////////////////////////////////////////////////////////
}

void AudioTrack::getNextAudioBlock (const juce::AudioSourceChannelInfo& bufferToFill)
{
    transportSource.getNextAudioBlock (bufferToFill);

    if (muted.load())
        bufferToFill.clearActiveBufferRegion();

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

void AudioTrack::setMuted (const bool shouldBeMuted)
{
    muted.store (shouldBeMuted);
}

bool AudioTrack::isMuted() const
{
    return muted.load();
}

const juce::String& AudioTrack::getName() const
{
    return bubbleStates.front()->getName();
}

juce::Colour AudioTrack::getColour() const
{
    return bubbleStates.front()->getColour();
}

std::vector<std::unique_ptr<BubbleComponent>>& AudioTrack::getBubbles()
{
    return bubbles;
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

float AudioTrack::getCurrentStereoCorrelation() const {
    return currentStereoCorrelation.load();
}

float AudioTrack::getCurrentCrestFactor() const {
    return currentCrestFactor.load();
}


void AudioTrack::analyzeBuffer (const juce::AudioSourceChannelInfo& bufferToFill)
{
    const auto peaks = measurePeaks (bufferToFill);

    updateLevel (peaks.rms);
    updateCrestFactor (peaks);
    updatePan (bufferToFill);
    updateStereoCorrelation (bufferToFill);
    updateDominantFrequency (bufferToFill, peaks.rms);
}

PeakMeasurement AudioTrack::measurePeaks (const juce::AudioSourceChannelInfo& bufferToFill) const
{
    PeakMeasurement peaks;

    for (int channel = 0; channel < bufferToFill.buffer->getNumChannels(); ++channel)
    {
        const auto rms = bufferToFill.buffer->getRMSLevel (
            channel,
            bufferToFill.startSample,
            bufferToFill.numSamples);

        peaks.rms = juce::jmax (peaks.rms, rms);

        const auto magnitude = bufferToFill.buffer->getMagnitude (
            channel,
            bufferToFill.startSample,
            bufferToFill.numSamples);

        peaks.magnitude = juce::jmax (peaks.magnitude, magnitude);
    }

    return peaks;
}

void AudioTrack::updateLevel (float peakRms)
{
    currentLevel.store (peakRms);
}

void AudioTrack::updateCrestFactor (const PeakMeasurement& peaks)
{
    // Crest factor (peak / RMS) approximates how transient this block is: a
    // sharp attack (snare, pluck) has a peak well above its RMS, a sustained
    // or heavily compressed sound has peak close to RMS. Used downstream as
    // a depth cue -- sharper transients read as more "forward" in a mix.
    const auto crestFactor = peaks.rms > 0.0f ? peaks.magnitude / peaks.rms : 1.0f;
    currentCrestFactor.store (juce::jlimit (DefaultAudio::crestFactorMin, DefaultAudio::crestFactorMax, crestFactor));
}

void AudioTrack::updatePan (const juce::AudioSourceChannelInfo& bufferToFill)
{
    if (bufferToFill.buffer->getNumChannels() < 2)
    {
        currentPan.store (0.0f);
        return;
    }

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

void AudioTrack::updateStereoCorrelation (const juce::AudioSourceChannelInfo& bufferToFill)
{
    if (bufferToFill.buffer->getNumChannels() < 2)
    {
        currentStereoCorrelation.store (1.0f);
        return;
    }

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
    const auto correlation = denominator > 0.0f ? crossEnergy / denominator : 0.0f;

    currentStereoCorrelation.store (juce::jlimit (-1.0f, 1.0f, correlation));
}

void AudioTrack::updateDominantFrequency (const juce::AudioSourceChannelInfo& bufferToFill, float peakRms)
{
    const auto* leftChannel = bufferToFill.buffer->getReadPointer (0, bufferToFill.startSample);

    for (int i = 0; i < bufferToFill.numSamples; ++i)
        pushNextSampleIntoFifo (leftChannel[i]);

    if (! nextFFTBlockReady)
        return;

    nextFFTBlockReady = false;

    // Skip near-silent blocks so the estimate holds its last value instead
    // of chasing noise floor bins (the bubble is hidden below this level anyway).
    if (peakRms >= DefaultBubble::silenceThresholdVisibility)
        currentFreq.store (computeDominantFrequency());
}

void AudioTrack::pushNextSampleIntoFifo (float sample) noexcept
{
    if (fifoIndex == fftSize)
    {
        if (! nextFFTBlockReady)
        {
            std::fill (fftData.begin(), fftData.end(), 0.0f);
            std::copy (fifo.begin(), fifo.end(), fftData.begin());
            nextFFTBlockReady = true;
        }

        fifoIndex = 0;
    }

    fifo[(size_t) fifoIndex++] = sample;
}

float AudioTrack::computeDominantFrequency()
{
    fftWindow.multiplyWithWindowingTable (fftData.data(), (size_t) fftSize);
    forwardFFT.performFrequencyOnlyForwardTransform (fftData.data(), true);

    const auto binForFrequency = [this] (float frequencyHz)
    {
        return static_cast<int> (frequencyHz * static_cast<float> (fftSize) / static_cast<float> (currentSampleRate));
    };

    const auto lowBin = juce::jmax (1, binForFrequency (minDominantFrequencyHz));
    const auto highBin = juce::jmin (fftSize / 2 - 2, binForFrequency (maxDominantFrequencyHz));

    if (highBin <= lowBin)
        return currentFreq.load();

    auto globalPeakBin = lowBin;
    auto globalPeakMagnitude = fftData[(size_t) lowBin];

    for (int bin = lowBin + 1; bin <= highBin; ++bin)
    {
        if (fftData[(size_t) bin] > globalPeakMagnitude)
        {
            globalPeakMagnitude = fftData[(size_t) bin];
            globalPeakBin = bin;
        }
    }

    // Octave-error mitigation: raw peak-picking tends to lock onto a strong
    // overtone instead of the fundamental on harmonically rich tones (bass,
    // vocals, guitar). Prefer the lowest local peak that is still strong
    // enough to plausibly be the fundamental, falling back to the global
    // peak for noisy/percussive content that has no such earlier peak.
    auto chosenBin = globalPeakBin;
    const auto strongEnoughThreshold = globalPeakMagnitude * fundamentalMagnitudeRatio;

    for (int bin = lowBin + 1; bin < highBin; ++bin)
    {
        const auto magnitude = fftData[(size_t) bin];
        const bool isLocalPeak = magnitude > fftData[(size_t) bin - 1] && magnitude >= fftData[(size_t) bin + 1];

        if (isLocalPeak && magnitude >= strongEnoughThreshold)
        {
            chosenBin = bin;
            break;
        }
    }

    const auto refinedBin = interpolatePeakBin (chosenBin);

    return refinedBin * static_cast<float> (currentSampleRate) / static_cast<float> (fftSize);
}

float AudioTrack::interpolatePeakBin (int bin) const noexcept
{
    // Quadratic interpolation on the log-magnitude spectrum around the peak
    // bin, for sub-bin frequency precision (a plain bin index is ~21.5 Hz
    // wide at 2048 samples / 44.1 kHz, coarse relative to a semitone in the
    // bass register).
    constexpr auto logEpsilon = 1.0e-9f;

    const auto y0 = std::log (fftData[(size_t) bin - 1] + logEpsilon);
    const auto y1 = std::log (fftData[(size_t) bin] + logEpsilon);
    const auto y2 = std::log (fftData[(size_t) bin + 1] + logEpsilon);

    const auto denominator = y0 - 2.0f * y1 + y2;

    if (std::abs (denominator) < 1.0e-6f)
        return static_cast<float> (bin);

    const auto delta = 0.5f * (y0 - y2) / denominator;

    return static_cast<float> (bin) + delta;
}