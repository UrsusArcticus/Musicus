#include "PlaylistComponent.h"
#include "TextDialog.h"

#include <utility>

namespace musicus {

PlaylistComponent::PlaylistComponent() {
    addAndMakeVisible(topBar);
    topBar.addAndMakeVisible(addPlaylist);
    addPlaylist.setButtonText("New Playlist");
    addPlaylist.onClick = [this]() { showCreatePlaylistDialog(); };

    playlistBox.setModel(this);
    addAndMakeVisible(playlistBox);
    addAndMakeVisible(noPlaylistLabel);
    noPlaylistLabel.setText("No playlists", juce::dontSendNotification);
    noPlaylistLabel.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(createPlaylistButton);
    createPlaylistButton.setButtonText("Create Playlist");
    createPlaylistButton.onClick = [this]() { showCreatePlaylistDialog(); };
    playlistBox.setModel(this);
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
    songsTableModel.setSongSelectedHandler([this](Song* song) { library->selectSong(song); });

    topBar.setVisible(false);
    playlistBox.setVisible(false);
    songsTable.setVisible(false);
    noPlaylistLabel.setVisible(true);
}

void PlaylistComponent::showPlaylistComponents() {
    topBar.setVisible(true);
    playlistBox.setVisible(true);
    songsTable.setVisible(true);
    noPlaylistLabel.setVisible(false);
    createPlaylistButton.setVisible(false);
    resized();
}

void PlaylistComponent::showCreatePlaylistDialog() {
    TextDialog::showDialog("Create Playlist", "Enter a playlist name:",
        [this](const juce::String& name, bool accepted) {
            if (accepted) {
                library->createPlaylist(name.toStdString());
                if (library->hasPlaylists() == 1) {
                    showPlaylistComponents();
                }
                playlistBox.updateContent();
            }
        });
}

void PlaylistComponent::setLibrary(Library* _library) {
    library = _library;
    const bool hasPlaylists = library->hasPlaylists();
    library->setPlaylistsChangedHandler([this]() {
        playlistBox.updateContent();
        songsTable.updateContent();
    });
    playlistBox.setVisible(hasPlaylists);
    songsTable.setVisible(hasPlaylists);
    noPlaylistLabel.setVisible(!hasPlaylists);
    createPlaylistButton.setVisible(!hasPlaylists);
    playlistBox.updateContent();
    if (hasPlaylists) {
        playlistBox.selectRow(0, juce::dontSendNotification);
    }
    resized();
}

void PlaylistComponent::setSongSelectedHandler(std::function<void(Song*)> handler) {
    songSelectedHandler = std::move(handler);
    songsTableModel.setSongSelectedHandler(songSelectedHandler);
}

void PlaylistComponent::setPlaylistCreatedHandler(std::function<void(const juce::String&)> handler) {
    playlistCreatedHandler = std::move(handler);
}

int PlaylistComponent::getNumRows() {
    return library == nullptr ? 0 : static_cast<int>(library->getPlaylists()->size());
}

void PlaylistComponent::paintListBoxItem(int rowNumber, juce::Graphics& graphics, int width,
                                         int height, bool rowIsSelected) {
    const auto playlists = library->getPlaylists();
    if (rowNumber < 0 || static_cast<std::size_t>(rowNumber) >= playlists->size()) {
        return;
    }

    graphics.fillAll(rowIsSelected ? juce::Colours::lightblue
                                   : getLookAndFeel().findColour(juce::ListBox::backgroundColourId));
    graphics.setColour(getLookAndFeel().findColour(juce::ListBox::textColourId));
    graphics.setFont(juce::Font(juce::FontOptions(14.0f)));
    graphics.drawText((*playlists)[static_cast<std::size_t>(rowNumber)]->getName(),
                      6, 0, width - 12, height, juce::Justification::centredLeft, true);
}

void PlaylistComponent::selectedRowsChanged(int selectedRow) {
    const auto playlists = library->getPlaylists();
    if (selectedRow >= 0 && static_cast<std::size_t>(selectedRow) < playlists->size()) {
        selectedPlaylist = (*playlists)[static_cast<std::size_t>(selectedRow)];
        songsTableModel.setPlaylist(selectedPlaylist);
        songsTable.updateContent();
    }
}

void PlaylistComponent::resized() {
    auto bounds = getLocalBounds();
    if (!library->hasPlaylists()) {
        const int contentWidth = bounds.getWidth() > 200 ? 200 : bounds.getWidth() - 20;
        const int contentX = bounds.getX() + (bounds.getWidth() - contentWidth) / 2;
        const int buttonY = bounds.getY() + (bounds.getHeight() / 2) - 5;
        noPlaylistLabel.setBounds(contentX, buttonY - 35, contentWidth, 25);
        createPlaylistButton.setBounds(contentX, buttonY, contentWidth, 50);
    } else {
        topBar.setBounds(bounds.removeFromTop(50));
        addPlaylist.setBounds(topBar.getLocalBounds().reduced(12).removeFromLeft(150));
        playlistBox.setBounds(bounds.removeFromLeft(bounds.getWidth() * 3 / 10));
        songsTable.setBounds(bounds);
    }
}

}
