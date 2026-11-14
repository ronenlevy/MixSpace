#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include "NCAbackground/NcaEngine.h"

class AppRoot : public juce::Component
{
public:
    AppRoot();

    void resized() override;

private:
    void showStartScreen();
    void showMainComponent (const juce::File& stemsFolder);

    juce::File findFileByName (const juce::String& fileName) const;
    std::unique_ptr<NcaEngine> loadNcaBackground() const;
    std::vector<juce::File> resolveStemFiles (const juce::File& stemsFolder) const;

    std::unique_ptr<juce::Component> currentScreen;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (AppRoot)
};
