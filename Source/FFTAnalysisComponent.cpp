/*
  ==============================================================================

    FFTAnalysisComponent.cpp
    Created: 6 Dec 2026 7:43:06pm
    Author:  Philipp Otte

  ==============================================================================
*/

#include "FFTAnalysisComponent.h"
#include <iostream>

using namespace juce;

FFTAnalysisComponent::FFTAnalysisComponent() {
    fftDataGenerator.changeOrder(FFTOrder::order2048);
}

FFTAnalysisComponent::~FFTAnalysisComponent() {}

void FFTAnalysisComponent::paint(juce::Graphics& g) {
    if (!prepared) return;
    
    //auto responseArea = getLocalBounds();
    
    //fftPath.applyTransform(AffineTransform().translation(responseArea.getX(), responseArea.getY()));
            
    g.setColour(juce::Colours::aqua); //purple- Colour(97u, 18u, 167u)
    g.strokePath(fftPath, PathStrokeType(1.f));
    /*
    auto rightChannelFFTPath = rightPathProducer.getPath();
    rightChannelFFTPath.applyTransform(AffineTransform().translation(responseArea.getX(), responseArea.getY()));
            
    g.setColour(Colour(215u, 201u, 134u));
    g.strokePath(rightChannelFFTPath, PathStrokeType(1.f));
     */
}

template<typename BlockType>
void FFTDataGenerator<BlockType>::produceFFTDataForRendering (
    const juce::AudioBuffer<float>& audioData,
    const float negativeInfinity)
{
    const auto fftSize = getFFTSize();

    fftData.assign (fftData.size(), 0);
    auto* readIndex = audioData.getReadPointer (0);
    std::copy (readIndex, readIndex + fftSize, fftData.begin());

    // first apply a windowing function to our data
    window->multiplyWithWindowingTable (fftData.data(), fftSize);

    // then render our FFT data
    forwardFFT->performFrequencyOnlyForwardTransform (fftData.data());

    const int numBins = static_cast<int> (fftSize / 2);

    // normalize the FFT values
    for (int i = 0; i < numBins; ++i)
    {
        auto v = fftData[i];

        if (! std::isinf (v) && ! std::isnan (v))
            v /= static_cast<float> (numBins);
        else
            v = 0.0f;

        fftData[i] = v;
    }

    // convert them to decibels
    for (int i = 0; i < numBins; ++i)
        fftData[i] = juce::Decibels::gainToDecibels (fftData[i], negativeInfinity);

    fftDataFifo.push (fftData);
}

template<typename BlockType>
void FFTDataGenerator<BlockType>::changeOrder (FFTOrder newOrder)
{
    order = newOrder;
    const auto fftSize = getFFTSize();

    forwardFFT = std::make_unique<juce::dsp::FFT> (order);
    window = std::make_unique<juce::dsp::WindowingFunction<float>> (
        fftSize,
        juce::dsp::WindowingFunction<float>::blackmanHarris);

    fftData.clear();
    fftData.resize (fftSize * 2, 0);

    fftDataFifo.prepare (fftData.size());
}

template struct FFTDataGenerator<std::vector<float>>;

template<typename PathType>
void AnalyzerPathGenerator<PathType>::generatePath (
    const std::vector<float>& renderData,
    juce::Rectangle<float> fftBounds,
    int fftSize,
    float binWidth,
    float negativeInfinity)
{
    auto top = fftBounds.getY();
    auto bottom = fftBounds.getHeight();
    auto width = fftBounds.getWidth();

    int numBins = static_cast<int> (fftSize / 2);

    PathType p;
    p.preallocateSpace (3 * static_cast<int> (fftBounds.getWidth()));

    auto map = [bottom, top, negativeInfinity] (float v)
    {
        return juce::jmap (v,
                           negativeInfinity, 0.0f,
                           float (bottom + 10), top);
    };

    auto y = map (renderData[0]);

    if (std::isnan (y) || std::isinf (y))
        y = bottom;

    p.startNewSubPath (0, y);

    const int pathResolution = 2;

    for (int binNum = 1; binNum < numBins; binNum += pathResolution)
    {
        y = map (renderData[binNum]);

        if (! std::isnan (y) && ! std::isinf (y))
        {
            auto binFreq = binNum * binWidth;
            auto normalizedBinX = juce::mapFromLog10 (binFreq, 20.0f, 20000.0f);
            int binX = std::floor (normalizedBinX * width);
            p.lineTo (binX, y);
        }
    }

    pathFifo.push (p);
}

template struct AnalyzerPathGenerator<juce::Path>;

void FFTAnalysisComponent::timerCallback()
{
    if (!audioSource->isReady()) {
        return;
    }
    juce::AudioBuffer<float> buffer = audioSource->getAudioBuffer();
    fftDataGenerator.produceFFTDataForRendering (buffer, -48.f);

    const auto fftSize = fftDataGenerator.getFFTSize();
    const auto binWidth = audioSource->getSampleRate() / double (fftSize);
    const auto fftBounds = getLocalBounds().toFloat();

    while (fftDataGenerator.getNumAvailableFFTDataBlocks() > 0)
    {
        std::vector<float> fftData;

        if (fftDataGenerator.getFFTData (fftData))
            pathGenerator.generatePath (fftData, fftBounds, fftSize, binWidth, -48.f);
    }

    while (pathGenerator.getNumPathsAvailable() > 0)
        pathGenerator.getPath (fftPath);
    
    if (!prepared) prepared = true;

    repaint();
}

void FFTAnalysisComponent::startAnalyzing()
{
    if (audioSource == nullptr)
    {
        stopTimer();
        jassertfalse;
        return;
    }

    startTimerHz (60);
}

void FFTAnalysisComponent::stopAnalyzing()
{
    stopTimer();
    fftPath.clear();
    prepared = false;
    repaint();
}

void FFTAnalysisComponent::resized()
{
    repaint();
}
