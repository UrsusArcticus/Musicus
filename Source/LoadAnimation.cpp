#include "LoadAnimation.h"
#include <utility>

LoadAnimation::LoadAnimation() : progressBar(progress, juce::ProgressBar::Style::linear)
{
    addChildComponent(progressBar);
    startTimerHz(200);
}

LoadAnimation::LoadAnimation(LoadAnimationStyle style) : progressBar(progress, juce::ProgressBar::Style::linear)
{
    addChildComponent(progressBar);
    setStyle(style);
}

void LoadAnimation::paint (juce::Graphics& g)
{
    g.fillAll (juce::Colour::fromRGBA (0u, 0u, 0u, 178u));

    if (loadAnimationStyle == PROGRESS_BAR || loadAnimationStyle == BOTH) {
        const auto bounds = progressBar.getBounds();
        g.setColour(juce::Colours::white);
        g.drawText(text,
                   bounds.getX(),
                   bounds.getY() + bounds.getHeight() + 20,
                   bounds.getWidth(),
                   bounds.getHeight(),
                   juce::Justification::centred);
        if ( loadAnimationStyle == PROGRESS_BAR )
            return;
    }

    const auto bounds = getLocalBounds();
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
    g.setColour(juce::Colours::white);
    g.drawText(text,
               bounds.getX(),
               bounds.getCentreY() + radius + 20,
               bounds.getWidth(),
               50,
               juce::Justification::centred);
}

void LoadAnimation::resized()
{
    auto bounds = getLocalBounds();
    spinnerSize = juce::jmin(bounds.getWidth(), bounds.getHeight()) * 0.6f;
    
    progressBar.setBounds(bounds.withSizeKeepingCentre(spinnerSize, juce::jmin(20, bounds.getHeight())));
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

void LoadAnimation::setProgress (double percentage)
{
    progress = juce::jlimit(0.0, 100.0, percentage) / 100.0;
    repaint();
}

void LoadAnimation::setText (std::string newText)
{
    text = std::move(newText);
    repaint();
}

void LoadAnimation::setStyle(LoadAnimationStyle style)
{
    if (loadAnimationStyle == style)
        return;

    loadAnimationStyle = style;
    progressBar.setVisible(style == PROGRESS_BAR);
    if (style == SPINNER)
        startTimerHz(200);
    else
        stopTimer();

    repaint();
}
