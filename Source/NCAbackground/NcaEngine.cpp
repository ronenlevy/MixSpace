#include "NcaEngine.h"
#include <algorithm>
#include <cmath>

NcaEngine::NcaEngine (const juce::File& onnxModelFile, int gridSize)
    : size (gridSize),
      state (static_cast<size_t> (chn * gridSize * gridSize), 0.0f),
      shape { 1, chn, gridSize, gridSize },
      rateMap (static_cast<size_t> (gridSize * gridSize), 0.0f),
      env (ORT_LOGGING_LEVEL_WARNING, "texture_nca"),
      session (env, onnxModelFile.getFullPathName().toStdString().c_str(), Ort::SessionOptions {}),
      memInfo (Ort::MemoryInfo::CreateCpu (OrtArenaAllocator, OrtMemTypeDefault)),
      rng (std::random_device {}())
{
}

// Uniform per-cell speed: every cell in the grid uses the same baseline rate.
void NcaEngine::computeRateMap()
{
    std::fill (rateMap.begin(), rateMap.end(), params.getBaselineSpeed());
}

void NcaEngine::step()
{
    const int h = size, w = size;
    computeRateMap();

    // run the trained delta model
    const char* inputNames[] = { "state" };
    const char* outputNames[] = { "delta" };

    Ort::Value inputTensor = Ort::Value::CreateTensor<float> (
        memInfo, state.data(), state.size(), shape.data(), shape.size());
    auto outputs = session.Run (Ort::RunOptions { nullptr }, inputNames, &inputTensor, 1, outputNames, 1);
    const float* delta = outputs[0].GetTensorData<float>();

    // stochastic per-cell update, gated by the per-cell rate
    for (int row = 0; row < h; ++row)
    {
        for (int col = 0; col < w; ++col)
        {
            const float rate = rateMap[(size_t) (row * w + col)];
            const float mask = std::floor (uniform (rng) + rate);
            if (mask == 0.0f)
                continue;

            for (int c = 0; c < chn; ++c)
            {
                const int idx = (c * h + row) * w + col;
                state[(size_t) idx] += delta[idx] * mask;
            }
        }
    }
}

void NcaEngine::advanceFrame()
{
    for (int i = 0; i < params.getStepsPerFrame(); ++i)
        step();
}

juce::Image NcaEngine::renderToImage() const
{
    juce::Image image (juce::Image::RGB, size, size, false);
    juce::Image::BitmapData bitmap (image, juce::Image::BitmapData::writeOnly);

    for (int row = 0; row < size; ++row)
    {
        for (int col = 0; col < size; ++col)
        {
            float rgb[3];
            for (int c = 0; c < 3; ++c)
            {
                const float v = state[(size_t) ((c * size + row) * size + col)] + 0.5f;
                rgb[(size_t) c] = std::clamp (v, 0.0f, 1.0f);
            }
            bitmap.setPixelColour (col, row, juce::Colour::fromFloatRGBA (rgb[0], rgb[1], rgb[2], 1.0f));
        }
    }

    return image;
}
