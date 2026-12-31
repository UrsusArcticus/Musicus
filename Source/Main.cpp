/*
  ==============================================================================

    This file contains the basic startup code for a JUCE application.

  ==============================================================================
*/

#include <JuceHeader.h>
#include "Config.h"
#include "MainComponent.h"
#include <iostream>

//==============================================================================
class MusicusApplication  : public juce::JUCEApplication
{
public:
    //==============================================================================
    MusicusApplication() {}

    const juce::String getApplicationName() override       { return ProjectInfo::projectName; }
    const juce::String getApplicationVersion() override    { return ProjectInfo::versionString; }
    bool moreThanOneInstanceAllowed() override             { return true; }

    //==============================================================================
    void initialise (const juce::String& commandLine) override
    {
        // This method is where you should put your application's initialisation code..

        mainWindow.reset (new MainWindow (getApplicationName()));
    }

    void shutdown() override
    {
        // Add your application's shutdown code here..

        mainWindow = nullptr; // (deletes our window)
    }

    //==============================================================================
    void systemRequestedQuit() override
    {
        // This is called when the app is being asked to quit: you can ignore this
        // request and let the app carry on running, or call quit() to allow the app to close.
        quit();
    }

    void anotherInstanceStarted (const juce::String& commandLine) override
    {
        // When another instance of the app is launched while this one is running,
        // this method is invoked, and the commandLine parameter tells you what
        // the other instance's command-line arguments were.
    }

    //==============================================================================
    /*
        This class implements the desktop window that contains an instance of
        our MainComponent class.
    */
    class MainWindow    : public juce::DocumentWindow
    {
        MainComponent *mainCmp;
        musicus::Config *config;
        bool saving = false;
    public:
        MainWindow (juce::String name)
            : DocumentWindow (name,
                              juce::Desktop::getInstance().getDefaultLookAndFeel()
                                                          .findColour (juce::ResizableWindow::backgroundColourId),
                              DocumentWindow::allButtons)
        {
            setUsingNativeTitleBar (true);
            mainCmp = new MainComponent();
            mainCmp->setLibraryCreatedHandler([this](string path) { config->setLibraryPath(path);});
            setContentOwned (mainCmp, true);
            config = new musicus::Config();
            bool configLoaded = config->loadConfig();

            if ( configLoaded ) {
                if ( ! config->getLibraryPath().empty() && config->libraryExists() ) {
                    mainCmp->getMusicLibrary()->loadLibrary(config->getLibraryPath());
                    mainCmp->showLibraryView();
                } else if ( ! config->getLibraryPath().empty() ) {
                    juce::NativeMessageBox::showMessageBoxAsync(juce::MessageBoxIconType::WarningIcon, "Library error",
                                                                juce::String::fromUTF8(("The last used library " + config->getLibraryPath()
                                                                                        + " was not found.").c_str()));
                    config->setLibraryPath("");
                }
            }

           #if JUCE_IOS || JUCE_ANDROID
            setFullScreen (true);
           #else
            setResizable (true, true);
            if ( configLoaded && !config->getWindowState().empty()) {
                restoreWindowStateFromString(config->getWindowState());
            } else {
                centreWithSize (getWidth(), getHeight());
            }
           #endif

            setVisible (true);
        }

        void closeButtonPressed() override
        {
            if ( saving ) return;
            saveStateAndQuit();
        }
        
        void saveStateAndQuit() {
            saving = true;
            config->setWindowState(getWindowStateAsString().toStdString());
            config->saveConfig();
            mainCmp->saveLibraryAndQuit();
        }

        /* Note: Be careful if you override any DocumentWindow methods - the base
           class uses a lot of them, so by overriding you might break its functionality.
           It's best to do all your work in your content component instead, but if
           you really have to override any DocumentWindow methods, make sure your
           subclass also calls the superclass's method.
        */

    private:
        JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MainWindow)
    };

private:
    std::unique_ptr<MainWindow> mainWindow;
};

//==============================================================================
// This macro generates the main() routine that launches the app.
START_JUCE_APPLICATION (MusicusApplication)
