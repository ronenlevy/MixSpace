#include "StemSeparationRunner.h"
#include <iostream>

namespace
{
    void forwardOutputToConsole (juce::ChildProcess& process)
    {
        constexpr int bufferSize = 4096;
        char buffer[bufferSize];
        while (const auto bytesRead = process.readProcessOutput (buffer, bufferSize))
        {
            if (bytesRead < 0)
                break;

            std::cout.write (buffer, bytesRead).flush();
        }
    }
}

StemSeparationRunner::StemSeparationRunner()
    : juce::Thread ("StemSeparationRunner")
{
}

StemSeparationRunner::~StemSeparationRunner()
{
    // Note: if separation is still running, this blocks app shutdown until
    // the external process finishes -- acceptable for now, not handled.
    stopThread (-1);
}

void StemSeparationRunner::start (const juce::File& sourceFileToUse,
                                   std::function<void (bool, juce::File)> onFinishedCallback)
{
    sourceFile = sourceFileToUse;
    onFinished = std::move (onFinishedCallback);
    startThread();
}

void StemSeparationRunner::run()
{
    const auto candidateDirs = {
        juce::File::getCurrentWorkingDirectory(),
        juce::File::getSpecialLocation (juce::File::currentExecutableFile).getParentDirectory()
    };

    juce::File projectRoot;
    for (const auto& dir : candidateDirs)
    {
        if (dir.getChildFile ("Py_scripts/separate.py").existsAsFile())
        {
            projectRoot = dir;
            break;
        }
    }

    bool success = false;
    juce::File resultFolder;

    if (projectRoot != juce::File {})
    {
        juce::StringArray command;
        command.add (projectRoot.getChildFile ("Py_scripts/venv/bin/python").getFullPathName());
        command.add (projectRoot.getChildFile ("Py_scripts/separate.py").getFullPathName());
        command.add (sourceFile.getFullPathName());
        command.add ("--full");

        juce::ChildProcess process;
        if (process.start (command))
        {
            forwardOutputToConsole (process);
            success = process.waitForProcessToFinish (-1) && process.getExitCode() == 0;
        }

        resultFolder = projectRoot.getChildFile ("OutputStems").getChildFile (sourceFile.getFileNameWithoutExtension());
    }

    juce::MessageManager::callAsync ([callback = onFinished, success, resultFolder]
    {
        if (callback != nullptr)
            callback (success, resultFolder);
    });
}
