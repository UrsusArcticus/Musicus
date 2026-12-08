/*
  ==============================================================================

    FFTAudioTransportSource.cpp
    Created: 24 Oct 2026 5:39:00pm
    Author:  Philipp Otte

  ==============================================================================
*/

#include "FFTAudioTransportSource.h"
#include <iostream>

void FFTAudioTransportSource::prepareToPlay (int samplesPerBlockExpected, double sampleRate)
{
    transportSource.prepareToPlay (samplesPerBlockExpected, sampleRate);
}

void FFTAudioTransportSource::releaseResources()
{
    transportSource.releaseResources();
}

void FFTAudioTransportSource::getNextAudioBlock (const juce::AudioSourceChannelInfo& bufferToFill)
{
    transportSource.getNextAudioBlock (bufferToFill);

    const int numChannels = bufferToFill.buffer->getNumChannels();
    const int numSamples = bufferToFill.numSamples;

    buffer.setSize (numChannels, numSamples, false, false, true);

    for (int channel = 0; channel < numChannels; ++channel)
        buffer.copyFrom (channel, 0, *bufferToFill.buffer, channel,
                         bufferToFill.startSample, numSamples);
    if (!ready) ready = true;
}

void FFTAudioTransportSource::setSource (juce::PositionableAudioSource* newSource,
                                         int readAheadBufferSize,
                                         juce::TimeSliceThread* readAheadThread,
                                         double sourceSampleRate)
{
    transportSource.setSource (newSource, readAheadBufferSize, readAheadThread,
                               sourceSampleRate);
    this->sourceSampleRate = sourceSampleRate;
}

void FFTAudioTransportSource::start()
{
    transportSource.start();
}

void FFTAudioTransportSource::stop()
{
    transportSource.stop();
}

void FFTAudioTransportSource::setPosition (double positionInSeconds)
{
    transportSource.setPosition (positionInSeconds);
}

double FFTAudioTransportSource::getCurrentPosition() const
{
    return transportSource.getCurrentPosition();
}

double FFTAudioTransportSource::getLengthInSeconds() const
{
    return transportSource.getLengthInSeconds();
}

bool FFTAudioTransportSource::isPlaying() const
{
    return transportSource.isPlaying();
}

bool FFTAudioTransportSource::hasStreamFinished() const
{
    return transportSource.hasStreamFinished();
}
