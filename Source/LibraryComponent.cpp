#include "LibraryComponent.h"

namespace musicus {

LibraryComponent::LibraryComponent() {
    artistTableModel.setColours(getLookAndFeel().findColour(juce::ListBox::textColourId),
                                getLookAndFeel().findColour(juce::ListBox::backgroundColourId));
    songTableModel.setColours(getLookAndFeel().findColour(juce::ListBox::textColourId),
                              getLookAndFeel().findColour(juce::ListBox::backgroundColourId));

    addAndMakeVisible(artistTable);
    artistTable.getHeader().addColumn("Artist", 1, 200);
    artistTable.setModel(&artistTableModel);

    addAndMakeVisible(albumView);

    addAndMakeVisible(songTable);
    songTable.getHeader().addColumn("Track", 1, 50);
    songTable.getHeader().addColumn("Song Name", 2, 200);
    songTable.getHeader().addColumn("Duration", 3, 100);
    songTable.setModel(&songTableModel);
}

void LibraryComponent::setLibrary(Library* newLibrary) {
    library = newLibrary;
    artistTableModel.setLibrary(library);
    songTableModel.setLibrary(library);

    if (library != nullptr) {
        library->onArtistSelect([this] {
            songTable.deselectAllRows();
            albumView.refresh();
            songTable.updateContent();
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
    albumView.setLibrary(library);
    songTable.updateContent();
    repaint();
}

void LibraryComponent::resized() {
    auto bounds = getLocalBounds();
    const int artistWidth = bounds.getWidth() / 5;
    const int songWidth = bounds.getWidth() * 3 / 10;
    const int albumWidth = bounds.getWidth() - artistWidth - songWidth;

    artistTable.setBounds(bounds.removeFromLeft(artistWidth));
    albumView.setBounds(bounds.removeFromLeft(albumWidth));
    songTable.setBounds(bounds);
}

}
