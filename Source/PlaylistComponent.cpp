#include "PlaylistComponent.h"

namespace musicus {

PlaylistComponent::PlaylistComponent() {
    playlistBox.setModel(this);
    addAndMakeVisible(playlistBox);
    addAndMakeVisible(noPlaylistLabel);
    noPlaylistLabel.setText("No playlists", juce::dontSendNotification);
    noPlaylistLabel.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(createPlaylistButton);
    createPlaylistButton.setButtonText("Create Playlist");
    createPlaylistButton.onClick = [this]() {
        juce::NativeMessageBox::showMessageBoxAsync(juce::AlertWindow::InfoIcon, "Playlist", "Create Playlist");
    };

    songsTableModel.setColours(getLookAndFeel().findColour(juce::ListBox::textColourId),
                               getLookAndFeel().findColour(juce::ListBox::backgroundColourId));
    addAndMakeVisible(songsTable);
    songsTable.getHeader().addColumn("Track", 1, 50);
    songsTable.getHeader().addColumn("Song", 2, 220);
    songsTable.getHeader().addColumn("Artist", 3, 180);
    songsTable.getHeader().addColumn("Album", 4, 180);
    songsTable.getHeader().addColumn("Duration", 5, 90);
    songsTable.setModel(&songsTableModel);

    playlistBox.setVisible(false);
    songsTable.setVisible(false);
    noPlaylistLabel.setVisible(true);
}

void PlaylistComponent::setPlaylists(const std::vector<Playlist*>& newPlaylists) {
    playlists.clear();
    for (auto* playlist : newPlaylists) {
        if (playlist != nullptr) {
            playlists.push_back(playlist);
        }
    }

    const bool hasPlaylists = !playlists.empty();
    playlistBox.setVisible(hasPlaylists);
    songsTable.setVisible(hasPlaylists);
    noPlaylistLabel.setVisible(!hasPlaylists);
    createPlaylistButton.setVisible(!hasPlaylists);
    playlistBox.updateContent();

    if (hasPlaylists) {
        playlistBox.selectRow(0, juce::dontSendNotification);
        setPlaylist(playlists.front());
    } else {
        playlistBox.deselectAllRows();
        setPlaylist(nullptr);
    }
    resized();
}

void PlaylistComponent::setPlaylist(Playlist* newPlaylist) {
    selectedPlaylist = newPlaylist;
    songsTableModel.setPlaylist(selectedPlaylist);
    songsTable.deselectAllRows();
    songsTable.updateContent();

    for (std::size_t row = 0; row < playlists.size(); ++row) {
        if (playlists[row] == selectedPlaylist) {
            playlistBox.selectRow(static_cast<int>(row), juce::dontSendNotification);
            break;
        }
    }
    repaint();
}

Playlist* PlaylistComponent::getPlaylist() const {
    return selectedPlaylist;
}

void PlaylistComponent::setSongSelectedHandler(std::function<void(Song*)> handler) {
    songSelectedHandler = std::move(handler);
    songsTableModel.setSongSelectedHandler(songSelectedHandler);
}

int PlaylistComponent::getNumRows() {
    return static_cast<int>(playlists.size());
}

void PlaylistComponent::paintListBoxItem(int rowNumber, juce::Graphics& graphics, int width,
                                         int height, bool rowIsSelected) {
    if (rowNumber < 0 || static_cast<std::size_t>(rowNumber) >= playlists.size()) {
        return;
    }

    graphics.fillAll(rowIsSelected ? juce::Colours::lightblue
                                   : getLookAndFeel().findColour(juce::ListBox::backgroundColourId));
    graphics.setColour(getLookAndFeel().findColour(juce::ListBox::textColourId));
    graphics.setFont(juce::Font(juce::FontOptions(14.0f)));
    graphics.drawText(playlists[static_cast<std::size_t>(rowNumber)]->getName(),
                      6, 0, width - 12, height, juce::Justification::centredLeft, true);
}

void PlaylistComponent::selectedRowsChanged(int selectedRow) {
    if (selectedRow >= 0 && static_cast<std::size_t>(selectedRow) < playlists.size()) {
        setPlaylist(playlists[static_cast<std::size_t>(selectedRow)]);
    }
}

void PlaylistComponent::resized() {
    auto bounds = getLocalBounds();
    if (playlists.empty()) {
        const int contentWidth = bounds.getWidth() > 200 ? 200 : bounds.getWidth() - 20;
        const int contentX = (bounds.getWidth() - contentWidth) / 2;
        const int buttonY = (bounds.getHeight() / 2) - 5;
        noPlaylistLabel.setBounds(contentX, buttonY - 35, contentWidth, 25);
        createPlaylistButton.setBounds(contentX, buttonY, contentWidth, 50);
    } else {
        playlistBox.setBounds(bounds.removeFromLeft(bounds.getWidth() * 3 / 10));
        songsTable.setBounds(bounds);
    }
}

}
