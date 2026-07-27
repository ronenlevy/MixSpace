#include "AppRoot.h"

/*
    MixSpaceApplication
    -------------------
    This is the main JUCE application entry point.

    It inherits from juce::JUCEApplication, which means it is responsible for
    the high-level application lifecycle:
    - starting the application
    - creating the main window
    - shutting the application down
    - responding to system quit requests

    This class should stay lightweight. It should only manage application-level
    concerns, such as creating MainWindow and connecting it to AppRoot.

    This class should NOT contain:
    - audio processing logic
    - audio analysis logic
    - bubble visualization logic
    - filesystem/file-picking logic
    - track management logic
    - DSP or ML logic

    In the current architecture, those responsibilities belong to AppRoot,
    MainComponent, AudioTrack, AudioAnalyzer, BubbleState, and BubbleComponent.

    Future rule:
    If new functionality is related to the musical/audio behavior of the app,
    it should probably not be added here.
*/
class MixSpaceApplication final : public juce::JUCEApplication
{
public:
    MixSpaceApplication() = default;

    const juce::String getApplicationName() override       { return "MixSpace"; }
    const juce::String getApplicationVersion() override    { return "0.0.1"; }
    bool moreThanOneInstanceAllowed() override              { return true; }

    //==============================================================================
    void initialise (const juce::String& commandLine) override
    {
        juce::ignoreUnused (commandLine);

        mainWindow.reset (new MainWindow (getApplicationName()));
    }

    void shutdown() override
    {
        mainWindow = nullptr;
    }

    //==============================================================================
    void systemRequestedQuit() override
    {
        quit();
    }

    void anotherInstanceStarted (const juce::String& commandLine) override
    {
        juce::ignoreUnused (commandLine);
    }

    //==============================================================================
    class MainWindow final : public juce::DocumentWindow
    {
    public:
        explicit MainWindow (juce::String name)
            : DocumentWindow (name,
                               juce::Desktop::getInstance().getDefaultLookAndFeel()
                                   .findColour (juce::ResizableWindow::backgroundColourId),
                               DocumentWindow::allButtons)
        {
            setUsingNativeTitleBar (true);
            setContentOwned (new AppRoot(), true);

           #if JUCE_IOS || JUCE_ANDROID
            setFullScreen (true);
           #else
            setResizable (true, true);
            centreWithSize (getWidth(), getHeight());
           #endif

            setVisible (true);
        }

        void closeButtonPressed() override
        {
            JUCEApplication::getInstance()->systemRequestedQuit();
        }

        JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MainWindow)
    };

private:
    std::unique_ptr<MainWindow> mainWindow;
};

//==============================================================================
START_JUCE_APPLICATION (MixSpaceApplication)
