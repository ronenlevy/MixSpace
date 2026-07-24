#pragma once

#include <juce_core/juce_core.h>
#include <juce_graphics/juce_graphics.h>
#include <onnxruntime_cxx_api.h>
#include <random>
#include <vector>
#include "NcaParams.h"

/**
 * Runs the trained Texture NCA model (exported to model.onnx) forward in
 * time. Owns the evolving state grid and the ONNX Runtime session; knows
 * nothing about where its output ends up on screen.
 */
class NcaEngine
{
public:
    NcaEngine (const juce::File& onnxModelFile, int gridSize);

    /// Advances the grid by exactly one micro-step, using the current params.
    void step();

    /// Advances the grid by one frame's worth of micro-steps
    /// (NcaParams::stepsPerFrame), using the current params.
    void advanceFrame();

    /// Renders the current grid state (first 3 channels + 0.5) as an RGB image.
    juce::Image renderToImage() const;

    void setBaselineSpeed (float newSpeed) { params.setBaselineSpeed (newSpeed); }
    void setStepsPerFrame (int newSteps) { params.setStepsPerFrame (newSteps); }

private:
    static constexpr int chn = 12;

    void computeRateMap();

    NcaParams params;

    int size;
    std::vector<float> state;        // chn * size * size, NCHW-like layout
    std::vector<int64_t> shape;

    // scratch buffer for computeRateMap, reused every step to avoid
    // reallocating a size*size float vector on every single call
    std::vector<float> rateMap;

    Ort::Env env;
    Ort::Session session;
    Ort::MemoryInfo memInfo;

    std::mt19937 rng;
    std::uniform_real_distribution<float> uniform { 0.0f, 1.0f };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (NcaEngine)
};
