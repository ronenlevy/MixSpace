#pragma once

#include <juce_core/juce_core.h>
#include <juce_graphics/juce_graphics.h>
#include <onnxruntime_cxx_api.h>
#include <random>
#include <vector>
#include "NcaParams.h"


class NcaEngine
{
public:
    NcaEngine (const juce::File& onnxModelFile, int gridSize);

    void step();
    void advanceFrame();
    juce::Image renderToImage() const;

    void setBaselineSpeed (float newSpeed) { params.setBaselineSpeed (newSpeed); }
    void setStepsPerFrame (int newSteps) { params.setStepsPerFrame (newSteps); }

private:
    static constexpr int chn = 12;

    void computeRateMap();

    NcaParams params;

    int size;
    std::vector<float> state;
    std::vector<int64_t> shape;
    std::vector<float> rateMap;

    Ort::Env env;
    Ort::Session session;
    Ort::MemoryInfo memInfo;

    std::mt19937 rng;
    std::uniform_real_distribution<float> uniform { 0.0f, 1.0f };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (NcaEngine)
};
