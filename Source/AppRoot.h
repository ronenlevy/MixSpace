#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include "NCAbackground/NcaEngine.h"

/**
 * Owns whichever top-level screen is currently showing and swaps between
 * them. Always starts on the launch screen; once the user picks a folder
 * (or doesn't) and hits Start there, swaps in MainComponent.
 *
 * Also owns all filesystem lookup (finding files on disk, loading the NCA
 * model) needed to get MainComponent ready to run -- MainComponent itself
 * only ever receives already-resolved inputs, so it can stay focused on
 * actually running the app rather than locating things for it.
 *
 * This is the one place in the app that knows more than one screen exists --
 * neither screen knows about the other or about this class.
 */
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
