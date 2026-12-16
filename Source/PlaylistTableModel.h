#pragma once

#include <functional>
#include <JuceHeader.h>
#include "Playlist.h"

namespace musicus {

class PlaylistTableModel : public juce::TableListBoxModel {
public:
    void setPlaylist(Playlist* playlist);
    Playlist* getPlaylist() const;
    void setColours(juce::Colour textColour, juce::Colour backgroundColour);
    void setSongSelectedHandler(std::function<void(Song*)> handler);

    int getNumRows() override;
    void paintCell(juce::Graphics& graphics, int rowNumber, int columnId,
                   int width, int height, bool rowIsSelected) override;
    void paintRowBackground(juce::Graphics& graphics, int rowNumber, int width,
                            int height, bool rowIsSelected) override;
    void cellClicked(int rowNumber, int columnId, const juce::MouseEvent& event) override;

private:
    juce::Font font{juce::FontOptions(14.0f)};
    juce::Colour textColour;
    juce::Colour backgroundColour;
    Playlist* playlist = nullptr;
    std::function<void(Song*)> songSelectedHandler;
};

}
