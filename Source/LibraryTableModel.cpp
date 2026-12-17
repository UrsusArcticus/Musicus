#include "LibraryTableModel.h"

void musicus::LibraryTableModel::setColours(juce::Colour textColour, juce::Colour backgroundColor) {
    this->textColour = textColour;
    this->backgroundColor = backgroundColor;
}

void musicus::LibraryTableModel::setLibrary(musicus::Library* library) {
    this->library = library;
}

int musicus::LibraryTableModel::getNumRows() {
    if (library == nullptr) {
        return 0;
    }
    switch (type) {
        case musicus::MusicusTableType::ARTISTS:
            return library->getArtistCount();
        case musicus::MusicusTableType::ALBUMS:
            if (library->hasSelectedArtist()) {
                return (int)library->getSelectedArtist()->getAlbums()->size();
            }
            break;
        case musicus::MusicusTableType::SONGS:
            if (library->hasSelectedAlbum()
                && library->getSelectedArtist()->hasAlbum(library->getSelectedAlbum())) {
                return (int)library->getSelectedAlbum()->getSongs()->size();
            }
    }
    return 0;
}

void musicus::LibraryTableModel::paintCell(juce::Graphics& g, int rowNumber, int columnId, int width, int height, bool rowIsSelected) {
    g.setColour (rowIsSelected ? juce::Colours::darkblue : this->textColour);
    g.setFont (font);
    switch (type) {
        case musicus::MusicusTableType::ARTISTS:
            g.drawText (library->getArtistNameAt(rowNumber), 2, 0, width - 4, height, juce::Justification::centredLeft, true);
            break;
        case musicus::MusicusTableType::ALBUMS:
            if (library->hasSelectedArtist()) {
                g.drawText (library->getAlbumNameAt(rowNumber), 2, 0, width - 4, height, juce::Justification::centredLeft, true);
            }
            break;
        case musicus::MusicusTableType::SONGS:
            if (library->hasSelectedAlbum()) {
                if (columnId == 1) {
                    g.drawText(library->getSongTrackAt(rowNumber), 2, 0, width - 4, height,
                               juce::Justification::centredLeft, true);
                } else if (columnId == 2){
                    g.drawText (library->getSongNameAt(rowNumber), 2, 0, width - 4, height,
                                juce::Justification::centredLeft, true);
                } else {
                    g.drawText (library->getSongDurationAt(rowNumber), 2, 0, width - 4, height,
                                juce::Justification::centredLeft, true);
                }
            }
    }
    //g.setColour (this->backgroundColor);
    //g.fillRect (width - 1, 0, 1, height);
}

void musicus::LibraryTableModel::paintRowBackground(juce::Graphics& g, int rowNumber, int /*width*/, int /*height*/, bool rowIsSelected) {
    if (rowIsSelected)
        g.fillAll (juce::Colours::lightblue);
    else
        g.fillAll(this->backgroundColor);
}

void musicus::LibraryTableModel::setType(MusicusTableType type) {
    this->type = type;
}

void musicus::LibraryTableModel::cellClicked(int rowNumber, int columnId, const juce::MouseEvent &e) {
    if (library == nullptr) {
        return;
    }
    switch (type) {
        case musicus::MusicusTableType::ARTISTS:
            library->selectArtistAt(rowNumber);
            break;
        case musicus::MusicusTableType::ALBUMS:
            library->selectAlbumAt(rowNumber);
            break;
        case musicus::MusicusTableType::SONGS:
            if ( e.mods.isPopupMenu() ) {
                showPopupMenuForRow(rowNumber, columnId, e);
                break;
            }
            library->selectSongAt(rowNumber);
    }
}

void musicus::LibraryTableModel::showPopupMenuForRow(int rowNumber, int columnId, const juce::MouseEvent &event) {
    juce::PopupMenu menu;
    menu.addItem (1, "Add to Playlist");
    auto options = juce::PopupMenu::Options()
                               .withTargetComponent (nullptr)
                               .withMousePosition();
    menu.showMenuAsync (options, [this, rowNumber] (int result) {
        if (result == 0)
            return; // menu dismissed
        if (result == 1 ) {
            juce::NativeMessageBox::showMessageBoxAsync(juce::MessageBoxIconType::InfoIcon,
                                                        "Add song to playlist",
                                                        "Add song " + library->getSongNameAt(rowNumber) + " to playlist");
        }
    });
}
