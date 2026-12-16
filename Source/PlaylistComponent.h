#pragma once

#include <functional>
#include <JuceHeader.h>
#include "Playlist.h"
#include "PlaylistTableModel.h"

namespace musicus {

class PlaylistComponent : public juce::Component, private juce::ListBoxModel {
public:
    PlaylistComponent();

    void setPlaylist(Playlist* playlist);
    Playlist* getPlaylist() const;
    void setSongSelectedHandler(std::function<void(Song*)> handler);
    void resized() override;

private:
    juce::ListBox playlistBox;
    PlaylistTableModel songsTableModel;
    juce::TableListBox songsTable;
    std::vector<Playlist*> playlists;
    Playlist* selectedPlaylist = nullptr;
    std::function<void(Song*)> songSelectedHandler;
    juce::TextButton createPlaylistButton;
};

}
