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
// Keeps the 
class AnalysisAudioTransportSource : public juce::AudioSource
{
public:
    AnalysisAudioTransportSource() = default;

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
    void setBufferSize (int numSamples);

    double getCurrentPosition() const;
    double getLengthInSeconds() const;
    bool isPlaying() const;
    bool hasStreamFinished() const;
    juce::AudioBuffer<float> getAudioBuffer() { return buffer; }
    bool isReady() { return ready; }
    double getSampleRate() { return sourceSampleRate; }

private:
    juce::AudioTransportSource transportSource;
    juce::AudioBuffer<float> buffer;
    std::atomic<int> bufferSize { 0 };
    std::atomic<bool> ready = false;
    double sourceSampleRate;
};
