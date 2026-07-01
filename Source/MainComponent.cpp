#include "MainComponent.h"

//==============================================================================
MainComponent::MainComponent()
{
    setSize (900, 600);
}

MainComponent::~MainComponent()
{
}

//==============================================================================
void MainComponent::paint (juce::Graphics& g)
{
    g.fillAll (getLookAndFeel().findColour (juce::ResizableWindow::backgroundColourId));

    g.setColour (juce::Colours::white);
    g.setFont (15.0f);
    g.drawFittedText ("Hello World!", getLocalBounds(), juce::Justification::centred, 1);
}

void MainComponent::resized()
{
    // This is generally where you'll want to lay out the positions of any
    // subcomponents in your component..
}
