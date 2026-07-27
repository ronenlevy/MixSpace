#include "StartScreenComponent.h"

StartScreenComponent::StartScreenComponent (std::unique_ptr<NcaEngine> ncaEngineToUse)
    : ncaEngine (std::move (ncaEngineToUse))
{
    setOpaque (true);

    titleLabel.setFont (juce::Font (54.0f, juce::Font::bold));
    titleLabel.setColour (juce::Label::textColourId, juce::Colour (0xff2b2b2b));
    titleLabel.setJustificationType (juce::Justification::centred);
    addAndMakeVisible (titleLabel);

    chooseFolderButton.onClick = [this] { chooseFolder(); };
    addAndMakeVisible (chooseFolderButton);

    selectedFolderLabel.setJustificationType (juce::Justification::centred);
    addAndMakeVisible (selectedFolderLabel);

    chooseSourceFileButton.onClick = [this] { chooseSourceFile(); };
    addAndMakeVisible (chooseSourceFileButton);

    selectedSourceFileLabel.setJustificationType (juce::Justification::centred);
    addAndMakeVisible (selectedSourceFileLabel);

    startSeparationButton.onClick = [this] { startSeparation(); };
    startSeparationButton.setEnabled (false);
    addAndMakeVisible (startSeparationButton);

    separationStatusLabel.setJustificationType (juce::Justification::centred);
    addAndMakeVisible (separationStatusLabel);

    startButton.onClick = [this]
    {
        if (onStartClicked != nullptr)
            onStartClicked (selectedFolder);
    };
    startButton.setEnabled (false);

    addAndMakeVisible (startButton);

    startTimerHz (60);
}

StartScreenComponent::~StartScreenComponent()
{
    stopTimer();
}

void StartScreenComponent::paint (juce::Graphics& g)
{
    if (ncaEngine != nullptr)
        g.drawImage (ncaEngine->renderToImage(), getLocalBounds().toFloat(), juce::RectanglePlacement::fillDestination);
    else
        g.fillAll (getLookAndFeel().findColour (juce::ResizableWindow::backgroundColourId));
}

void StartScreenComponent::resized()
{
    auto area = getLocalBounds().withSizeKeepingCentre (340, 410);

    titleLabel.setBounds (area.removeFromTop (70));
    area.removeFromTop (20);

    chooseFolderButton.setBounds (area.removeFromTop (36));
    area.removeFromTop (6);
    selectedFolderLabel.setBounds (area.removeFromTop (24));
    area.removeFromTop (20);

    chooseSourceFileButton.setBounds (area.removeFromTop (36));
    area.removeFromTop (6);
    selectedSourceFileLabel.setBounds (area.removeFromTop (24));
    area.removeFromTop (6);
    startSeparationButton.setBounds (area.removeFromTop (36));
    area.removeFromTop (6);
    separationStatusLabel.setBounds (area.removeFromTop (24));
    area.removeFromTop (20);

    startButton.setBounds (area.removeFromTop (36));
}

void StartScreenComponent::timerCallback()
{
    if (ncaEngine != nullptr)
    {
        ncaEngine->advanceFrame();
        repaint();
    }
}

void StartScreenComponent::chooseFolder()
{
    // Native panel. Opening it briefly pauses the NCA background's timer --
    // that's inherent to how macOS presents the panel, not something in our
    // own code; tried and ruled out working around it (see conversation).
    fileChooser = std::make_unique<juce::FileChooser> ("Choose a folder with stems to work on");

    constexpr auto chooserFlags = juce::FileBrowserComponent::openMode
                                 | juce::FileBrowserComponent::canSelectDirectories;

    fileChooser->launchAsync (chooserFlags, [this] (const juce::FileChooser& chooser)
    {
        const auto folder = chooser.getResult();

        if (folder != juce::File {})
        {
            selectedFolder = folder;
            selectedFolderLabel.setText (folder.getFileName(), juce::dontSendNotification);
            startButton.setEnabled (true);
        }
    });
}

void StartScreenComponent::chooseSourceFile()
{
    fileChooser = std::make_unique<juce::FileChooser> ("Choose a song to separate", juce::File(), "*.mp3;*.wav");

    constexpr auto chooserFlags = juce::FileBrowserComponent::openMode
                                 | juce::FileBrowserComponent::canSelectFiles;

    fileChooser->launchAsync (chooserFlags, [this] (const juce::FileChooser& chooser)
    {
        const auto file = chooser.getResult();

        if (file != juce::File {})
        {
            selectedSourceFile = file;
            selectedSourceFileLabel.setText (file.getFileName(), juce::dontSendNotification);
            startSeparationButton.setEnabled (true);
        }
    });
}

void StartScreenComponent::startSeparation()
{
    setControlsEnabled (false);
    separationStatusLabel.setText ("Separating... this can take a while", juce::dontSendNotification);

    separationRunner.start (selectedSourceFile, [this] (bool success, juce::File resultFolder)
    {
        if (success)
        {
            if (onStartClicked != nullptr)
                onStartClicked (resultFolder);
        }
        else
        {
            separationStatusLabel.setText ("Separation failed -- see the log for details", juce::dontSendNotification);
            setControlsEnabled (true);
        }
    });
}

void StartScreenComponent::setControlsEnabled (bool enabled)
{
    chooseFolderButton.setEnabled (enabled);
    chooseSourceFileButton.setEnabled (enabled);
    startSeparationButton.setEnabled (enabled && selectedSourceFile.existsAsFile());
    startButton.setEnabled (enabled && selectedFolder.isDirectory());
}
