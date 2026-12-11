/*
  ==============================================================================

    EqualizerAnimation.h

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include <array>

/*
 The Equalizer is just a graphical gimmick and a decoration, it does not actually analyse any audio data
 */
class EqualizerAnimation : public juce::Component, private juce::Timer
{
public:
    EqualizerAnimation();
    ~EqualizerAnimation() override;

    void paint (juce::Graphics& g) override;
    void resized() override;
    void animate();
    void stop();

private:
    void timerCallback() override;

    static constexpr std::size_t numBars = 5;
    std::array<float, numBars> bars;
    std::array<float, numBars> barTargets;
    bool stopping = false;
};
