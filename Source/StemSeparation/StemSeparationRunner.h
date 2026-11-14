#pragma once
#include <juce_core/juce_core.h>
#include <juce_events/juce_events.h>


class StemSeparationRunner : private juce::Thread
{
public:
    StemSeparationRunner();
    ~StemSeparationRunner() override;

    void start (const juce::File& sourceFile,
                std::function<void (bool success, juce::File resultFolder)> onFinished);

private:
    void run() override;

    juce::File sourceFile;
    std::function<void (bool, juce::File)> onFinished;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (StemSeparationRunner)
};
