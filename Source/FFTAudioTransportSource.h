/*
  ==============================================================================

    FFTAudioTransportSource.h
    Created: 24 Oct 2026 5:38:41pm
    Author:  Philipp Otte

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>

// Wraps around a 
class FFTAudioTransportSource : public juce::AudioTransportSource {
    
    juce::AudioBuffer<float> buffer;
    
    void getNextAudioBlock(juce::AudioSourceChannelInfo& bufferToFill);
};
