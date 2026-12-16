#include "LibraryComponent.h"

namespace musicus {

LibraryComponent::LibraryComponent() {
    artistTableModel.setColours(getLookAndFeel().findColour(juce::ListBox::textColourId),
                                getLookAndFeel().findColour(juce::ListBox::backgroundColourId));
    albumTableModel.setColours(getLookAndFeel().findColour(juce::ListBox::textColourId),
                               getLookAndFeel().findColour(juce::ListBox::backgroundColourId));
    songTableModel.setColours(getLookAndFeel().findColour(juce::ListBox::textColourId),
                              getLookAndFeel().findColour(juce::ListBox::backgroundColourId));

    addAndMakeVisible(artistTable);
    artistTable.getHeader().addColumn("Artist", 1, 200);
    artistTable.setModel(&artistTableModel);

    addAndMakeVisible(albumTable);
    albumTable.getHeader().addColumn("Album", 1, 200);
    albumTable.setModel(&albumTableModel);

    addAndMakeVisible(songTable);
    songTable.getHeader().addColumn("Track", 1, 50);
    songTable.getHeader().addColumn("Song Name", 2, 200);
    songTable.getHeader().addColumn("Duration", 3, 100);
    songTable.setModel(&songTableModel);
}

void LibraryComponent::setLibrary(Library* newLibrary) {
    library = newLibrary;
    artistTableModel.setLibrary(library);
    albumTableModel.setLibrary(library);
    songTableModel.setLibrary(library);

    if (library != nullptr) {
        library->onArtistSelect([this] {
            albumTable.deselectAllRows();
            songTable.deselectAllRows();
            albumTable.updateContent();
            songTable.updateContent();
            albumTable.repaint();
            songTable.repaint();
        });
        library->onAlbumSelect([this] {
            songTable.deselectAllRows();
            songTable.updateContent();
            songTable.repaint();
        });
        library->onSongSelect([this](Song* song) {
            if (songSelectedHandler) {
                songSelectedHandler(song);
            }
        });
    }

    refresh();
}

Library* LibraryComponent::getLibrary() const {
    return library;
}

void LibraryComponent::setSongSelectedHandler(std::function<void(Song*)> handler) {
    songSelectedHandler = std::move(handler);
}

void LibraryComponent::refresh() {
    artistTable.updateContent();
    albumTable.updateContent();
    songTable.updateContent();
    repaint();
}

void LibraryComponent::resized() {
    auto bounds = getLocalBounds();
    const int artistWidth = bounds.getWidth() / 5;
    const int songWidth = bounds.getWidth() * 3 / 10;
    const int albumWidth = bounds.getWidth() - artistWidth - songWidth;

    artistTable.setBounds(bounds.removeFromLeft(artistWidth));
    albumTable.setBounds(bounds.removeFromLeft(albumWidth));
    songTable.setBounds(bounds);
}

}
