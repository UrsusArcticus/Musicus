#pragma once

#include <JuceHeader.h>

class LoadAnimation : public juce::Component, juce::Timer {
public:
    LoadAnimation();

    void paint (juce::Graphics& g) override;
    void setColor (juce::Colour newColor);
private:
    void timerCallback() override;
    int spinnerSize = 500;
    int angle = 0;
    juce::Colour color = juce::Colour(167u, 80u, 255u);
};
