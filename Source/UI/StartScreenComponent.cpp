#include "StartScreenComponent.h"
#include "../AudioTrack/TrackColourPalette.h"

StartScreenComponent::StartScreenComponent (std::unique_ptr<NcaEngine> ncaEngineToUse)
    : ncaEngine (std::move (ncaEngineToUse))
{
    setOpaque (true);
    setLookAndFeel (&lookAndFeel);

    const auto secondaryButtonColour = juce::Colour (0xff1c2530);

    // The button that actually launches you into the mix visualization is
    // tinted with a colour from that visualization's own palette (sky blue),
    // instead of an unrelated accent colour -- a small, deliberate callback
    // rather than a generic "primary CTA" colour.
    const auto accentColour = TrackColourPalette::colourFor (1);

    const auto secondaryTextColour = juce::Colours::white.withAlpha (0.75f);

    titleLabel.setFont (juce::Font (46.0f, juce::Font::bold).withExtraKerningFactor (0.03f));
    titleLabel.setColour (juce::Label::textColourId, juce::Colours::white);
    titleLabel.setJustificationType (juce::Justification::centred);
    addAndMakeVisible (titleLabel);

    chooseFolderButton.setColour (juce::TextButton::buttonColourId, secondaryButtonColour);
    chooseFolderButton.setColour (juce::TextButton::textColourOffId, juce::Colours::white);
    chooseFolderButton.onClick = [this] { chooseFolder(); };
    addAndMakeVisible (chooseFolderButton);

    selectedFolderLabel.setFont (juce::Font (15.0f));
    selectedFolderLabel.setColour (juce::Label::textColourId, secondaryTextColour);
    selectedFolderLabel.setJustificationType (juce::Justification::centred);
    addAndMakeVisible (selectedFolderLabel);

    chooseSourceFileButton.setColour (juce::TextButton::buttonColourId, secondaryButtonColour);
    chooseSourceFileButton.setColour (juce::TextButton::textColourOffId, juce::Colours::white);
    chooseSourceFileButton.onClick = [this] { chooseSourceFile(); };
    addAndMakeVisible (chooseSourceFileButton);

    selectedSourceFileLabel.setFont (juce::Font (15.0f));
    selectedSourceFileLabel.setColour (juce::Label::textColourId, secondaryTextColour);
    selectedSourceFileLabel.setJustificationType (juce::Justification::centred);
    addAndMakeVisible (selectedSourceFileLabel);

    startSeparationButton.setColour (juce::TextButton::buttonColourId, secondaryButtonColour);
    startSeparationButton.setColour (juce::TextButton::textColourOffId, juce::Colours::white);
    startSeparationButton.onClick = [this] { startSeparation(); };
    startSeparationButton.setEnabled (false);
    addAndMakeVisible (startSeparationButton);

    separationStatusLabel.setFont (juce::Font (15.0f));
    separationStatusLabel.setColour (juce::Label::textColourId, secondaryTextColour);
    separationStatusLabel.setJustificationType (juce::Justification::centred);
    addAndMakeVisible (separationStatusLabel);

    startButton.setColour (juce::TextButton::buttonColourId, accentColour);
    startButton.setColour (juce::TextButton::textColourOffId, juce::Colours::white);
    startButton.getProperties().set ("isPrimary", true);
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
    setLookAndFeel (nullptr);
}

void StartScreenComponent::paint (juce::Graphics& g)
{
    if (ncaEngine != nullptr)
        g.drawImage (ncaEngine->renderToImage(), getLocalBounds().toFloat(), juce::RectanglePlacement::fillDestination);
    else
        g.fillAll (getLookAndFeel().findColour (juce::ResizableWindow::backgroundColourId));

    // Pre-rendered, genuinely blurred glow (see rebuildControlsGlow()) --
    // same size, padding and density as the plain rectangle version (that
    // part was right), just with a soft edge instead of a crisp
    // mathematical boundary. A flat rectangle, and a ring of crisp
    // overlapping circles, both read as a flat vector shape sitting on top
    // of a painterly background rather than something that belongs in the
    // scene -- an actual soft edge is what was missing.
    g.drawImage (controlsGlow, controlsGlowBounds, juce::RectanglePlacement::fillDestination);
}

void StartScreenComponent::rebuildControlsGlow()
{
    constexpr float peakAlpha = 0.09f;
    constexpr float cornerRadius = 28.0f;
    constexpr float padding = 32.0f;
    constexpr float blurMargin = 150.0f; // room for the soft edge to fade out into, beyond the shape itself
    constexpr float downscaleFactor = 0.018f; // smaller = a softer/blurrier edge once scaled back up

    const auto shapeBounds = controlsArea.toFloat().expanded (padding);
    controlsGlowBounds = shapeBounds.expanded (blurMargin);

    const auto lowResWidth  = juce::jmax (2, (int) (controlsGlowBounds.getWidth()  * downscaleFactor));
    const auto lowResHeight = juce::jmax (2, (int) (controlsGlowBounds.getHeight() * downscaleFactor));

    controlsGlow = juce::Image (juce::Image::ARGB, lowResWidth, lowResHeight, true);

    juce::Graphics maskGraphics (controlsGlow);
    const auto scaleX = (float) lowResWidth  / controlsGlowBounds.getWidth();
    const auto scaleY = (float) lowResHeight / controlsGlowBounds.getHeight();

    const juce::Rectangle<float> shapeInLowRes (
        (shapeBounds.getX() - controlsGlowBounds.getX()) * scaleX,
        (shapeBounds.getY() - controlsGlowBounds.getY()) * scaleY,
        shapeBounds.getWidth()  * scaleX,
        shapeBounds.getHeight() * scaleY);

    maskGraphics.setColour (juce::Colours::black.withAlpha (peakAlpha));
    maskGraphics.fillRoundedRectangle (shapeInLowRes, cornerRadius * scaleX);
}

void StartScreenComponent::resized()
{
    auto area = getLocalBounds().withSizeKeepingCentre (360, 430);
    controlsArea = area;
    rebuildControlsGlow();

    titleLabel.setBounds (area.removeFromTop (70));
    area.removeFromTop (15);

    chooseFolderButton.setBounds (area.removeFromTop (40));
    area.removeFromTop (8);
    selectedFolderLabel.setBounds (area.removeFromTop (24));
    area.removeFromTop (8);

    chooseSourceFileButton.setBounds (area.removeFromTop (40));
    area.removeFromTop (8);
    selectedSourceFileLabel.setBounds (area.removeFromTop (24));
    area.removeFromTop (15);
    startSeparationButton.setBounds (area.removeFromTop (40));
    area.removeFromTop (8);
    separationStatusLabel.setBounds (area.removeFromTop (24));
    area.removeFromTop (2);

    startButton.setBounds (area.removeFromTop (40));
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
