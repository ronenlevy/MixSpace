#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include "../NCAbackground/NcaEngine.h"
#include "../StemSeparation/StemSeparationRunner.h"
#include "GlassButtonLookAndFeel.h"

/**
 * The app's launch screen: either pick a folder that already contains stems,
 * or pick a song to separate and let that generate one. Start stays disabled
 * until a folder is actually in hand -- there's no default/fallback content.
 * Shown over an animated NCA background.
 */
class StartScreenComponent : public juce::Component,
                              private juce::Timer
{
public:
    explicit StartScreenComponent (std::unique_ptr<NcaEngine> ncaEngineToUse);
    ~StartScreenComponent() override;

    void paint (juce::Graphics&) override;
    void resized() override;

    std::function<void (const juce::File&)> onStartClicked;

private:
    void timerCallback() override;
    void chooseFolder();
    void chooseSourceFile();
    void startSeparation();
    void setControlsEnabled (bool enabled);
    void rebuildControlsGlow();

    std::unique_ptr<NcaEngine> ncaEngine;
    std::unique_ptr<juce::FileChooser> fileChooser;

    juce::Label titleLabel { {}, "MIX SPACE" };

    juce::File selectedFolder;
    juce::TextButton chooseFolderButton { "Choose Folder" };
    juce::Label selectedFolderLabel { {}, "No folder selected" };

    juce::File selectedSourceFile;
    juce::TextButton chooseSourceFileButton { "Choose File to Separate" };
    juce::Label selectedSourceFileLabel { {}, "No file selected" };
    juce::TextButton startSeparationButton { "Start Separation" };
    juce::Label separationStatusLabel;
    StemSeparationRunner separationRunner;

    juce::TextButton startButton { "Start" };

    GlassButtonLookAndFeel lookAndFeel;

    // Bounds of the control cluster, computed once in resized() so the
    // background glow stays centred on it.
    juce::Rectangle<int> controlsArea;

    // The soft translucent glow behind the controls, pre-rendered (with a
    // genuinely blurred edge, not a crisp shape) into an image once in
    // resized() rather than redrawn from scratch every animation frame --
    // it never changes between resizes, only paint() drawing it does.
    juce::Image controlsGlow;
    juce::Rectangle<float> controlsGlowBounds;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (StartScreenComponent)
};
