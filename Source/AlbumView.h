#pragma once

#include <JuceHeader.h>
#include "Library.h"

namespace musicus {

class AlbumView final : public juce::Component, private juce::ListBoxModel {
public:
    AlbumView();
    void setLibrary(Library* newLibrary);
    void refresh();
    void resized() override;

private:
    struct Cover {
        juce::Image image;
        bool requested = false;
    };

    int getNumRows() override;
    juce::String getNameForRow(int row) override;
    void selectedRowsChanged(int row) override;
    void paintListBoxItem(int row, juce::Graphics& g, int width, int height, bool selected) override;
    static juce::Image readCover(const std::string& path);
    void requestCover(int row, std::string path);

    Library* library = nullptr;
    unsigned generation = 0;
    std::vector<Cover> covers;
    juce::ListBox list;
    juce::ThreadPool loader{1};
};

}
