/*
  ==============================================================================

    EqualizerAnimation.cpp

  ==============================================================================
*/

#include "EqualizerAnimation.h"

EqualizerAnimation::EqualizerAnimation()
{
    auto& random = juce::Random::getSystemRandom();

    for (std::size_t i = 0; i < numBars; ++i)
    {
        bars[i] = random.nextFloat();
        barTargets[i] = bars[i];
    }
}

EqualizerAnimation::~EqualizerAnimation()
{
}

void EqualizerAnimation::paint (juce::Graphics& g)
{
    const auto bounds = getLocalBounds();
    const auto barWidth = static_cast<float> (bounds.getWidth()) / static_cast<float> (numBars);

    g.setColour (juce::Colours::deepskyblue);

    for (std::size_t i = 0; i < numBars; ++i)
    {
        const auto barHeight = bars[i] * static_cast<float> (bounds.getHeight());
        const auto x = static_cast<float> (bounds.getX()) + static_cast<float> (i) * barWidth;
        const auto y = static_cast<float> (bounds.getBottom()) - barHeight;

        g.fillRect (x, y, barWidth, barHeight);
    }
}

void EqualizerAnimation::resized() {
}

void EqualizerAnimation::timerCallback()
{
    if (stopping)
    {
        bool allZero = true;

        for (auto& bar : bars)
        {
            bar += (0.0f - bar) * 0.25f;

            if (bar > 0.01f)
                allZero = false;
            else
                bar = 0.0f;
        }

        repaint();

        if (allZero)
        {
            stopping = false;
            stopTimer();
        }

        return;
    }

    auto& random = juce::Random::getSystemRandom();

    for (std::size_t i = 0; i < numBars; ++i)
    {
        if (std::abs (bars[i] - barTargets[i]) < 0.02f)
            barTargets[i] = random.nextFloat();

        bars[i] += (barTargets[i] - bars[i]) * 0.25f;
    }

    repaint();
}

void EqualizerAnimation::animate()
{
    stopping = false;

    auto& random = juce::Random::getSystemRandom();
    for (auto& target : barTargets)
        target = random.nextFloat();

    startTimer (60);
}

void EqualizerAnimation::stop()
{
    stopping = true;

    for (auto& target : barTargets)
        target = 0.0f;

    startTimer (60);
}
