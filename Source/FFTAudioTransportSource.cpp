/*
  ==============================================================================

    FFTAudioTransportSource.cpp
    Created: 24 Oct 2026 5:39:00pm
    Author:  Philipp Otte

  ==============================================================================
*/

#include "FFTAudioTransportSource.h"

void FFTAudioTransportSource::getNextAudioBlock(juce::AudioSourceChannelInfo& bufferToFill) {
    juce::AudioTransportSource::getNextAudioBlock(bufferToFill);
    this->buffer = juce::AudioBuffer<float>(*bufferToFill.buffer);
}
