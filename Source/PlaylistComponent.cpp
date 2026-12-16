#include "PlaylistComponent.h"

namespace musicus {

PlaylistComponent::PlaylistComponent() {
    if ( playlists.empty() ) {
        addAndMakeVisible(createPlaylistButton);
        createPlaylistButton.setButtonText("Test Message");
        createPlaylistButton.onClick = [this]() {
            juce::NativeMessageBox::showMessageBoxAsync(juce::AlertWindow::InfoIcon, "Playlist",                                                        "Create Playlist");
        };
        
    } else {
        addAndMakeVisible(playlistBox);
        songsTableModel.setColours(getLookAndFeel().findColour(juce::ListBox::textColourId),
                                   getLookAndFeel().findColour(juce::ListBox::backgroundColourId));
        addAndMakeVisible(songsTable);
        songsTable.getHeader().addColumn("Track", 1, 50);
        songsTable.getHeader().addColumn("Song", 2, 220);
        songsTable.getHeader().addColumn("Artist", 3, 180);
        songsTable.getHeader().addColumn("Album", 4, 180);
        songsTable.getHeader().addColumn("Duration", 5, 90);
        songsTable.setModel(&songsTableModel);
    }
    
}

void PlaylistComponent::setPlaylist(Playlist* newPlaylist) {
    selectedPlaylist = newPlaylist;
    songsTableModel.setPlaylist(selectedPlaylist);
    songsTable.deselectAllRows();
    songsTable.updateContent();
    repaint();
}

Playlist* PlaylistComponent::getPlaylist() const {
    return selectedPlaylist;
}

void PlaylistComponent::setSongSelectedHandler(std::function<void(Song*)> handler) {
    songSelectedHandler = std::move(handler);
    songsTableModel.setSongSelectedHandler(songSelectedHandler);
}

void PlaylistComponent::resized() {
    auto bounds = getLocalBounds();
    if ( playlists.empty() ) {
        createPlaylistButton.setBounds(bounds.getWidth() > 200 ? bounds.getWidth() / 2 - 100 : 10,
            (bounds.getHeight() / 2) - 5,
            bounds.getWidth() > 200 ? 200 : bounds.getWidth() - 20, 50);
    } else {
        playlistBox.setBounds(bounds.removeFromLeft(bounds.getWidth() * 3 / 10));
        songsTable.setBounds(bounds);
    }
}

}
