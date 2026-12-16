#pragma once

#include <functional>
#include <JuceHeader.h>
#include "Library.h"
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
    LibraryTableModel albumTableModel{MusicusTableType::ALBUMS};
    LibraryTableModel songTableModel{MusicusTableType::SONGS};
    juce::TableListBox artistTable;
    juce::TableListBox albumTable;
    juce::TableListBox songTable;
    Library* library = nullptr;
    std::function<void(Song*)> songSelectedHandler;
};

}
