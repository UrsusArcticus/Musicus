#include "PlaylistTableModel.h"

#include <utility>

namespace musicus {

void PlaylistTableModel::setPlaylist(Playlist* newPlaylist) {
    playlist = newPlaylist;
}

Playlist* PlaylistTableModel::getPlaylist() const {
    return playlist;
}

void PlaylistTableModel::setColours(juce::Colour newTextColour, juce::Colour newBackgroundColour) {
    textColour = newTextColour;
    backgroundColour = newBackgroundColour;
}

void PlaylistTableModel::setSongSelectedHandler(std::function<void(Song*)> handler) {
    songSelectedHandler = std::move(handler);
}

int PlaylistTableModel::getNumRows() {
    return playlist == nullptr ? 0 : static_cast<int>(playlist->getSongCount());
}

void PlaylistTableModel::paintCell(juce::Graphics& graphics, int rowNumber, int columnId,
                                   int width, int height, bool) {
    if (playlist == nullptr || rowNumber < 0) {
        return;
    }

    const auto* song = playlist->getSongAt(static_cast<std::size_t>(rowNumber));
    if (song == nullptr) {
        return;
    }

    juce::String text;
    switch (columnId) {
        case 1: text = song->getTrack(); break;
        case 2: text = song->getSongName(); break;
        case 3: text = song->getArtist(); break;
        case 4: text = song->getAlbum(); break;
        case 5: text = song->getDuration(); break;
        default: return;
    }

    graphics.setColour(textColour);
    graphics.setFont(font);
    graphics.drawText(text, 2, 0, width - 4, height, juce::Justification::centredLeft, true);
}

void PlaylistTableModel::paintRowBackground(juce::Graphics& graphics, int, int, int,
                                            bool rowIsSelected) {
    graphics.fillAll(rowIsSelected ? juce::Colours::lightblue : backgroundColour);
}

void PlaylistTableModel::cellClicked(int rowNumber, int, const juce::MouseEvent&) {
    if (playlist == nullptr || rowNumber < 0 || !songSelectedHandler) {
        return;
    }

    if (auto* song = playlist->getSongAt(static_cast<std::size_t>(rowNumber))) {
        songSelectedHandler(song);
    }
}

}
