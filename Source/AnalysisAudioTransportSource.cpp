/*
  ==============================================================================

    FFTAudioTransportSource.cpp
    Created: 24 Oct 2026 5:39:00pm
    Author:  Philipp Otte

  ==============================================================================
*/

#include "AnalysisAudioTransportSource.h"
#include <iostream>

void AnalysisAudioTransportSource::prepareToPlay (int samplesPerBlockExpected, double sampleRate)
{
    transportSource.prepareToPlay (samplesPerBlockExpected, sampleRate);
}

void AnalysisAudioTransportSource::releaseResources()
{
    transportSource.releaseResources();
}

void AnalysisAudioTransportSource::getNextAudioBlock (const juce::AudioSourceChannelInfo& bufferToFill)
{
    transportSource.getNextAudioBlock (bufferToFill);

    const int numChannels = bufferToFill.buffer->getNumChannels();
    const int numSamples = bufferToFill.numSamples;
    const int size = bufferSize.load (std::memory_order_acquire);

    if (size <= 0)
    {
        buffer.setSize (numChannels, numSamples, false, false, true);

        for (int channel = 0; channel < numChannels; ++channel)
            buffer.copyFrom (channel, 0, *bufferToFill.buffer, channel,
                             bufferToFill.startSample, numSamples);
    }
    else
    {
        if (buffer.getNumChannels() != numChannels || buffer.getNumSamples() != size)
            buffer.setSize (numChannels, size, false, true, true);

        const int samplesToCopy = juce::jmin (numSamples, size);
        const int sourceStart = bufferToFill.startSample + numSamples - samplesToCopy;
        const int shiftBy = size - samplesToCopy;

        for (int channel = 0; channel < numChannels; ++channel)
        {
            auto* destination = buffer.getWritePointer (channel);

            for (int sample = 0; sample < shiftBy; ++sample)
                destination[sample] = destination[sample + samplesToCopy];

            buffer.copyFrom (channel, shiftBy, *bufferToFill.buffer, channel,
                             sourceStart, samplesToCopy);
        }
    }

    if (!ready) ready = true;
}

void AnalysisAudioTransportSource::setSource (juce::PositionableAudioSource* newSource,
                                         int readAheadBufferSize,
                                         juce::TimeSliceThread* readAheadThread,
                                         double sourceSampleRate)
{
    transportSource.setSource (newSource, readAheadBufferSize, readAheadThread,
                               sourceSampleRate);
    this->sourceSampleRate = sourceSampleRate;
}

void AnalysisAudioTransportSource::start()
{
    transportSource.start();
}

void AnalysisAudioTransportSource::stop()
{
    transportSource.stop();
}

void AnalysisAudioTransportSource::setPosition (double positionInSeconds)
{
    transportSource.setPosition (positionInSeconds);
}

void AnalysisAudioTransportSource::setBufferSize (int numSamples)
{
    bufferSize.store (juce::jmax (1, numSamples), std::memory_order_release);
}

double AnalysisAudioTransportSource::getCurrentPosition() const
{
    return transportSource.getCurrentPosition();
}

double AnalysisAudioTransportSource::getLengthInSeconds() const
{
    return transportSource.getLengthInSeconds();
}

bool AnalysisAudioTransportSource::isPlaying() const
{
    return transportSource.isPlaying();
}

bool AnalysisAudioTransportSource::hasStreamFinished() const
{
    return transportSource.hasStreamFinished();
}
