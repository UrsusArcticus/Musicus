/*
  ==============================================================================

    FFTAnalysisComponent.h
    Created: 6 Dec 2026 7:43:06pm
    Author:  Philipp Otte

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
/*
struct PathProducer
{
    PathProducer(SingleChannelSampleFifo<juce::AudioBuffer<float>>& scsf) :
    leftChannelFifo(&scsf)
    {
        leftChannelFFTDataGenerator.changeOrder(FFTOrder::order2048);
        monoBuffer.setSize(1, leftChannelFFTDataGenerator.getFFTSize());
    }
    void process(juce::Rectangle<float> fftBounds, double sampleRate);
    juce::Path getPath() { return leftChannelFFTPath; }
private:
    SingleChannelSampleFifo<SimpleEQAudioProcessor::BlockType>* leftChannelFifo;
    
    juce::AudioBuffer<float> monoBuffer;
    
    FFTDataGenerator<std::vector<float>> fftDataGenerator;
    
    AnalyzerPathGenerator<juce::Path> pathProducer;
    
    juce::Path leftChannelFFTPath;
};
*/

struct FTTAnalysisComponent : juce::Component, juce::Timer
{
    FTTAnalysisComponent();
    ~FTTAnalysisComponent();
    
    void timerCallback() override;
    
    void paint(juce::Graphics& g) override;
    void resized() override;
    
private:
    //PathProducer leftPathProducer, rightPathProducer;
};
