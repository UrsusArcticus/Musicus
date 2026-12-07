/*
  ==============================================================================

    FFTAnalysisComponent.cpp
    Created: 6 Dec 2026 7:43:06pm
    Author:  Philipp Otte

  ==============================================================================
*/

#include "FFTAnalysisComponent.h"

using namespace juce;

void FTTAnalysisComponent::paint(juce::Graphics& g) {
    auto responseArea = getLocalBounds();
    /*
    auto leftChannelFFTPath = leftPathProducer.getPath();
    leftChannelFFTPath.applyTransform(AffineTransform().translation(responseArea.getX(), responseArea.getY()));
            
    g.setColour(Colour(97u, 18u, 167u)); //purple-
    g.strokePath(leftChannelFFTPath, PathStrokeType(1.f));
            
    auto rightChannelFFTPath = rightPathProducer.getPath();
    rightChannelFFTPath.applyTransform(AffineTransform().translation(responseArea.getX(), responseArea.getY()));
            */
    g.setColour(Colour(215u, 201u, 134u));
    //g.strokePath(rightChannelFFTPath, PathStrokeType(1.f));
}
