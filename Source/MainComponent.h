#pragma once

#include <functional>
#include <JuceHeader.h>
#include "Library.h"
#include "LibraryComponent.h"
#include "PlaylistComponent.h"
#include "Config.h"
#include "Timer.h"
#include "FFTAnalysisComponent.h"
#include "EqualizerAnimation.h"
#include "LoadAnimation.h"

enum MusicusViewType {
    EMPTY,
    LIBRARY,
    SCANNING
};

class MainComponent  : public juce::Component
{
public:
    //==============================================================================
    MainComponent();
    ~MainComponent() override;

    //==============================================================================
    void paint (juce::Graphics&) override;
    void resized() override;
    
    void saveLibraryAndQuit();
    void setLibraryCreatedHandler(std::function<void(string)> f);
    musicus::Library* getMusicLibrary() { return musicLibrary; }
    void showLibraryView();
    void showLoadAnimation(string);
    void showProgressBar();

private:
    juce::TabbedComponent mainTabbedComponent{ juce::TabbedButtonBar::TabsAtTop };
    musicus::LibraryComponent libraryComponent;
    musicus::PlaylistComponent playlistComponent;
    
    juce::TextButton createNewLibBtn;
    std::unique_ptr<juce::FileChooser> fc;
    MusicusViewType view = MusicusViewType::EMPTY;
    juce::Label songLabel;
    juce::Label artistLabel;
    juce::Label albumLabel;
    juce::Label trackLabel;
    juce::Label currentTime;
    juce::Label songLength;
    juce::TextButton pauseButton;
    juce::TextButton stopButton;
    juce::ImageComponent songImage;
    FFTAnalysisComponent fftAnalysis;
    EqualizerAnimation equalizerAnimation;
    LoadAnimation loadAnimation;

    juce::AudioFormatManager formatManager;
    std::unique_ptr<juce::AudioFormatReaderSource> readerSource;
    juce::AudioDeviceManager audioDeviceManager;
    juce::AudioSourcePlayer audioSourcePlayer;
    AnalysisAudioTransportSource transportSource;
    musicus::SongStatus s_status = musicus::SongStatus::NONE;
    musicus::Timer tm;
    musicus::Library* musicLibrary;
    std::function<void(string)> library_created_event = nullptr;
    const int PLAYER_PANEL_HEIGHT = 200;
    bool playerReady = false;

    void createNewLibrary();
    void playSong(musicus::Song* t);
    void paintProgressBar(juce::Graphics&);
    void updateSongView();
    void loadImage(musicus::Song*);
    void setupPlayer();

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MainComponent)
};
