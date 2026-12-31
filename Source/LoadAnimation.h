#pragma once

#include <JuceHeader.h>

enum LoadAnimationStyle {
    PROGRESS_BAR,
    SPINNER,
    BOTH
};

class LoadAnimation : public juce::Component, juce::Timer {
public:
    LoadAnimation();
    LoadAnimation(LoadAnimationStyle style);

    void paint (juce::Graphics& g) override;
    void resized() override;
    void setColor (juce::Colour newColor);
    void setProgress (double percentage);
    void setText (std::string text);
    void setStyle(LoadAnimationStyle style);
private:
    void timerCallback() override;
    int spinnerSize = 500;
    int angle = 0;
    juce::Colour color = juce::Colour(167u, 80u, 255u);
    double progress = 0;
    juce::ProgressBar progressBar;
    std::string text;
    LoadAnimationStyle loadAnimationStyle = SPINNER;
};
