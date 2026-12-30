#include "LoadAnimation.h"

LoadAnimation::LoadAnimation()
{
    startTimerHz(200);
}

void LoadAnimation::paint (juce::Graphics& g)
{
    g.fillAll (juce::Colour::fromRGBA (0u, 0u, 0u, 178u));

    const auto bounds = getLocalBounds();
    spinnerSize = juce::jmin(bounds.getWidth(), bounds.getHeight()) * 0.6f;
    juce::Path path;
    g.setColour(color);
    
    const float radius = spinnerSize * (juce::jmin(bounds.getWidth(), bounds.getHeight()) < 500 ? 0.5f : 0.3);
    const float angleRadians = juce::degreesToRadians(static_cast<float>(angle));
    
    path.addCentredArc (bounds.getCentreX(),
                         bounds.getCentreY(),
                         radius,
                         radius,
                         0.0f,
                         angleRadians,
                         angleRadians + juce::MathConstants<float>::pi + juce::MathConstants<float>::halfPi,
                         true);
    g.strokePath(path, juce::PathStrokeType(15.0f));
}

void LoadAnimation::timerCallback()
{
    angle = (angle + 1) % 360;
    repaint();
}

void LoadAnimation::setColor (juce::Colour newColor)
{
    color = newColor;
    repaint();
}
