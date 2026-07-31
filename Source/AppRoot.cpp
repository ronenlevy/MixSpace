#include "AppRoot.h"
#include "MainComponent.h"
#include "UI/StartScreenComponent.h"
#include "Constants/DefaultValues.h"
#include "Constants/FileNames.h"
#include <algorithm>

AppRoot::AppRoot()
{
    setSize (Window::defaultWidth, Window::defaultHeight);

    showStartScreen();
}

void AppRoot::showStartScreen()
{
    auto startScreen = std::make_unique<StartScreenComponent> (loadNcaBackground());

    startScreen->onStartClicked = [this] (const juce::File& stemsFolder) { showMainComponent (stemsFolder); };

    currentScreen = std::move (startScreen);
    addAndMakeVisible (*currentScreen);
    resized();
}

void AppRoot::showMainComponent (const juce::File& stemsFolder)
{
    currentScreen = std::make_unique<MainComponent> (loadNcaBackground(), resolveStemFiles (stemsFolder));
    addAndMakeVisible (*currentScreen);
    resized();
}

void AppRoot::resized()
{
    if (currentScreen != nullptr)
        currentScreen->setBounds (getLocalBounds());
}

juce::File AppRoot::findFileByName (const juce::String& fileName) const
{
    const auto candidateDirs = {
        juce::File::getCurrentWorkingDirectory(),
        juce::File::getSpecialLocation (juce::File::currentExecutableFile).getParentDirectory()
    };

    for (const auto& dir : candidateDirs)
    {
        auto file = dir.getChildFile (fileName);

        if (file.existsAsFile())
            return file;
    }

    return {};
}

std::unique_ptr<NcaEngine> AppRoot::loadNcaBackground() const
{
    const auto modelFile = findFileByName (FileNames::ncaModel);

    if (! modelFile.existsAsFile())
    {
        juce::Logger::writeToLog ("NCA model not found; falling back to a flat background fill.");
        return nullptr;
    }

    try
    {
        return std::make_unique<NcaEngine> (modelFile, DefaultNca::gridSize);
    }
    catch (const std::exception& e)
    {
        juce::Logger::writeToLog ("Failed to load NCA model: " + juce::String (e.what()));
        return nullptr;
    }
}

std::vector<juce::File> AppRoot::resolveStemFiles (const juce::File& stemsFolder) const
{
    std::vector<juce::File> files;

    for (const auto& file : stemsFolder.findChildFiles (juce::File::findFiles, false, "*.wav"))
        files.push_back (file);

    // Ronen - sorting the files in the folder by letters
    std::sort (files.begin(), files.end(), [] (const juce::File& a, const juce::File& b)
    {
        return a.getFileName() < b.getFileName();
    });

    return files;
}