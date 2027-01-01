#pragma once

#include <functional>
#include <JuceHeader.h>
#include "AlbumView.h"
#include "LibraryTableModel.h"

namespace musicus {

class LibraryComponent : public juce::Component {
public:
    LibraryComponent();

    void setLibrary(Library* library);
    Library* getLibrary() const;
    void setSongSelectedHandler(std::function<void(Song*)> handler);
    void refresh();
    void resized() override;

private:
    LibraryTableModel artistTableModel{MusicusTableType::ARTISTS};
    LibraryTableModel songTableModel{MusicusTableType::SONGS};
    juce::TableListBox artistTable;
    AlbumView albumView;
    juce::TableListBox songTable;
    Library* library = nullptr;
    std::function<void(Song*)> songSelectedHandler;
};

}
