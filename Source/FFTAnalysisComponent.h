/*
  ==============================================================================

    FFTAnalysisComponent.h
    Created: 6 Dec 2026 7:43:06pm
    Author:  Philipp Otte

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "FFTAudioTransportSource.h"
#include <array>

template<typename T>
struct Fifo
{
    void prepare(int numChannels, int numSamples)
    {
        static_assert( std::is_same_v<T, juce::AudioBuffer<float>>,
                      "prepare(numChannels, numSamples) should only be used when the Fifo is holding juce::AudioBuffer<float>");
        for( auto& buffer : buffers)
        {
            buffer.setSize(numChannels,
                           numSamples,
                           false,   //clear everything?
                           true,    //including the extra space?
                           true);   //avoid reallocating if you can?
            buffer.clear();
        }
    }
    
    void prepare(size_t numElements)
    {
        static_assert( std::is_same_v<T, std::vector<float>>,
                      "prepare(numElements) should only be used when the Fifo is holding std::vector<float>");
        for( auto& buffer : buffers )
        {
            buffer.clear();
            buffer.resize(numElements, 0);
        }
    }
    
    bool push(const T& t)
    {
        auto write = fifo.write(1);
        if( write.blockSize1 > 0 )
        {
            buffers[write.startIndex1] = t;
            return true;
        }
        
        return false;
    }
    
    bool pull(T& t)
    {
        auto read = fifo.read(1);
        if( read.blockSize1 > 0 )
        {
            t = buffers[read.startIndex1];
            return true;
        }
        
        return false;
    }
    
    int getNumAvailableForReading() const
    {
        return fifo.getNumReady();
    }
private:
    static constexpr int Capacity = 30;
    std::array<T, Capacity> buffers;
    juce::AbstractFifo fifo {Capacity};
};

enum FFTOrder
{
    order2048 = 11,
    order4096 = 12,
    order8192 = 13
};

template<typename BlockType>
struct FFTDataGenerator
{
    /**
     produces the FFT data from an audio buffer.
     */
    void produceFFTDataForRendering(const juce::AudioBuffer<float>& audioData, const float negativeInfinity);
    
    void changeOrder(FFTOrder newOrder);
    
    //==============================================================================
    int getFFTSize() const { return 1 << order; }
    int getNumAvailableFFTDataBlocks() const { return fftDataFifo.getNumAvailableForReading(); }
    //==============================================================================
    bool getFFTData(BlockType& fftData) { return fftDataFifo.pull(fftData); }
private:
    FFTOrder order;
    BlockType fftData;
    std::unique_ptr<juce::dsp::FFT> forwardFFT;
    std::unique_ptr<juce::dsp::WindowingFunction<float>> window;
    
    Fifo<BlockType> fftDataFifo;
};

template<typename PathType>
struct AnalyzerPathGenerator
{
    AnalyzerPathGenerator() = default;

    /*
     converts 'renderData[]' into a juce::Path
     */
    void generatePath(const std::vector<float>& renderData,
                      juce::Rectangle<float> fftBounds,
                      int fftSize,
                      float binWidth,
                      float negativeInfinity);

    int getNumPathsAvailable() const
    {
        return pathFifo.getNumAvailableForReading();
    }

    bool getPath(PathType& path)
    {
        return pathFifo.pull(path);
    }
    
    void setAudioSource(FFTAudioTransportSource *audioSource)
    {
        this->audioSource = audioSource;
    }
private:
    Fifo<PathType> pathFifo;
    FFTAudioTransportSource *audioSource = nullptr;
};


class FFTAnalysisComponent : public juce::Component, juce::Timer
{
public:
    FFTAnalysisComponent();
    ~FFTAnalysisComponent();
    
    void paint(juce::Graphics& g) override;
    void resized() override;
    void startAnalyzing();
    void stopAnalyzing();
    
    void setAudioSource(FFTAudioTransportSource* newSource)
    {
        audioSource = newSource;
        pathGenerator.setAudioSource(newSource);
    }
    
private:
    void timerCallback() override;
    
    FFTAudioTransportSource* audioSource = nullptr;
    AnalyzerPathGenerator<juce::Path> pathGenerator;
    FFTDataGenerator<std::vector<float>> fftDataGenerator;
    juce::Path fftPath;
    std::atomic<bool> prepared = false;
};

