#pragma once

#include <functional>
#include <vector>
#include <JuceHeader.h>
#include "Playlist.h"
#include "PlaylistTableModel.h"

namespace musicus {

class PlaylistComponent : public juce::Component, private juce::ListBoxModel {
public:
    PlaylistComponent();

    void setPlaylists(const std::vector<Playlist*>& playlists);
    void setPlaylist(Playlist* playlist);
    Playlist* getPlaylist() const;
    void setSongSelectedHandler(std::function<void(Song*)> handler);
    void setPlaylistCreatedHandler(std::function<void(const juce::String&)> handler);
    void resized() override;

private:
    int getNumRows() override;
    void paintListBoxItem(int rowNumber, juce::Graphics& graphics, int width,
                          int height, bool rowIsSelected) override;
    void selectedRowsChanged(int lastRowSelected) override;
    void showPlaylistComponents();
    void showCreatePlaylistDialog();

    juce::ListBox playlistBox;
    PlaylistTableModel songsTableModel;
    juce::TableListBox songsTable;
    std::vector<Playlist*> playlists;
    Playlist* selectedPlaylist = nullptr;
    std::function<void(Song*)> songSelectedHandler;
    juce::Label noPlaylistLabel;
    juce::TextButton createPlaylistButton;
    std::function<void(const juce::String&)> playlistCreatedHandler;
    juce::Component topBar;
    juce::TextButton addPlaylist;
};

}
