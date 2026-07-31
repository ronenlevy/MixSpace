#pragma once

#include <array>
#include <juce_audio_utils/juce_audio_utils.h>
#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_dsp/juce_dsp.h>
#include "../UI/BubbleComponent.h"
#include "../Models/BubbleState.h"

class AudioTrack : public juce::AudioSource
{
public:
    AudioTrack (std::unique_ptr<juce::AudioFormatReader> reader,
                const juce::String& trackName,
                int colourIndex);

    ~AudioTrack() override = default;

    void prepareToPlay (int samplesPerBlockExpected, double sampleRate) override;
    void getNextAudioBlock (const juce::AudioSourceChannelInfo& bufferToFill) override;
    void releaseResources() override;

    void start();
    void loopIfFinished();

    void setMuted (bool shouldBeMuted);
    bool isMuted() const;

    const juce::String& getName() const;

    std::vector<std::unique_ptr<BubbleComponent>>& getBubbles();

    float getCurrentLevel() const;
    float getCurrentPan() const;
    float getCurrentFreq() const;
    float getCurrentStereoCorrelation() const;
    float getCurrentCrestFactor() const;

private:
    void analyzeBuffer (const juce::AudioSourceChannelInfo& bufferToFill);

    /// /////////////////////////////////////////////////////////////////
    /// AI add this segment for a better way to measure the frequency ///
    /// /////////////////////////////////////////////////////////////////
    // Dominant-frequency detection (replaces the old Zero Crossing Rate estimate).
    void pushNextSampleIntoFifo (float sample) noexcept;
    float computeDominantFrequency();
    float interpolatePeakBin (int bin) const noexcept;
    /// /////////////////////////////////////////////////////////////////
    /// /////////////////////////////////////////////////////////////////

    std::unique_ptr<juce::AudioFormatReaderSource> readerSource;
    juce::AudioTransportSource transportSource;

    std::atomic<float> currentLevel { 0.0f };
    std::atomic<float> currentPan { 0.0f };
    std::atomic<float> currentFreq { 0.0f };
    std::atomic<float> currentStereoCorrelation { 0.0f };
    std::atomic<float> currentCrestFactor { 1.0f };
    std::atomic<bool> muted { false };


    double currentSampleRate { 44100.0 };

    /// /////////////////////////////////////////////////////////////////
    /// AI add this segment for a better way to measure the frequency ///
    /// /////////////////////////////////////////////////////////////////
    // Dominant-frequency detection via FFT peak-picking (mono, left channel).
    static constexpr int fftOrder = 11;
    static constexpr int fftSize = 1 << fftOrder;
    static constexpr float minDominantFrequencyHz = 20.0f;
    static constexpr float maxDominantFrequencyHz = 20000.0f;
    // How strong (relative to the global peak) an earlier, lower-frequency peak
    // must be to be treated as the fundamental instead of a stronger harmonic.
    static constexpr float fundamentalMagnitudeRatio = 0.4f;

    juce::dsp::FFT forwardFFT { fftOrder };
    juce::dsp::WindowingFunction<float> fftWindow { (size_t) fftSize, juce::dsp::WindowingFunction<float>::hann };

    std::array<float, (size_t) fftSize> fifo {};
    std::array<float, (size_t) fftSize * 2> fftData {};
    int fifoIndex = 0;
    bool nextFFTBlockReady = false;
    /// /////////////////////////////////////////////////////////////////
    /// /////////////////////////////////////////////////////////////////


    std::vector<std::unique_ptr<BubbleState>> bubbleStates;
    std::vector<std::unique_ptr<BubbleComponent>> bubbles;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (AudioTrack)
};