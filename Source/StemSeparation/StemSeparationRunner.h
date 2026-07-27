#pragma once

#include <juce_core/juce_core.h>
#include <juce_events/juce_events.h>

/**
 * Runs Py_scripts/separate.py on a background thread -- stem separation can
 * take well over a minute, so it can never run on the message thread.
 * Reports back via onFinished, always called on the message thread.
 */
class StemSeparationRunner : private juce::Thread
{
public:
    StemSeparationRunner();
    ~StemSeparationRunner() override;

    /// Starts separating sourceFile in the background. onFinished is always
    /// invoked on the message thread; resultFolder is only meaningful when
    /// success is true.
    void start (const juce::File& sourceFile,
                std::function<void (bool success, juce::File resultFolder)> onFinished);

private:
    void run() override;

    juce::File sourceFile;
    std::function<void (bool, juce::File)> onFinished;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (StemSeparationRunner)
};
