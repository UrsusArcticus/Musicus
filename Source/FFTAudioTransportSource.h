/*
  ==============================================================================

    FFTAudioTransportSource.h
    Created: 24 Oct 2026 5:38:41pm
    Author:  Philipp Otte

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>

// Wraps around an AudioTransportSource and forwards playback through AudioSource.
class FFTAudioTransportSource : public juce::AudioSource
{
public:
    FFTAudioTransportSource() = default;

    void prepareToPlay (int samplesPerBlockExpected, double sampleRate) override;
    void releaseResources() override;
    void getNextAudioBlock (const juce::AudioSourceChannelInfo& bufferToFill) override;

    void setSource (juce::PositionableAudioSource* newSource,
                    int readAheadBufferSize,
                    juce::TimeSliceThread* readAheadThread,
                    double sourceSampleRateToCorrectFor);

    void start();
    void stop();
    void setPosition (double positionInSeconds);

    double getCurrentPosition() const;
    double getLengthInSeconds() const;
    bool isPlaying() const;
    bool hasStreamFinished() const;

private:
    juce::AudioTransportSource transportSource;
    juce::AudioBuffer<float> buffer;
};
