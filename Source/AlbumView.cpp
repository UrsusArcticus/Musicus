#include "AlbumView.h"
#include "ID3Tag.h"

namespace musicus {

AlbumView::AlbumView() {
    list.setRowHeight(80);
    list.setModel(this);
    addAndMakeVisible(list);
}

void AlbumView::setLibrary(Library* newLibrary) {
    library = newLibrary;
    refresh();
}

void AlbumView::refresh() {
    ++generation;
    loader.removeAllJobs(false, 0);
    list.deselectAllRows();
    covers.clear();
    if (auto* artist = library ? library->getSelectedArtist() : nullptr)
        covers.resize(artist->getAlbums()->size());
    list.updateContent();
    list.scrollToEnsureRowIsOnscreen(0);
    list.repaint();
}

void AlbumView::resized() { list.setBounds(getLocalBounds()); }

int AlbumView::getNumRows() { return static_cast<int>(covers.size()); }

juce::String AlbumView::getNameForRow(int row) {
    return library->getAlbumNameAt(row);
}

void AlbumView::selectedRowsChanged(int row) {
    if (juce::isPositiveAndBelow(row, getNumRows()))
        library->selectAlbumAt(row);
}

void AlbumView::paintListBoxItem(int row, juce::Graphics& g, int width, int height, bool selected) {
    if (!juce::isPositiveAndBelow(row, getNumRows()))
        return;

    auto& cover = covers[row];
    if (!cover.requested) {
        cover.requested = true;
        auto* album = library->getSelectedArtist()->getAlbums()->at(row);
        if (!album->getSongs()->empty())
            requestCover(row, album->getSongs()->front()->getFile());
    }

    const auto colour = list.findColour(juce::ListBox::textColourId);
    if (selected)
        g.fillAll(colour.withAlpha(0.16f));

    auto bounds = juce::Rectangle<int>(width, height).reduced(8);
    const auto square = bounds.removeFromLeft(bounds.getHeight());
    if (cover.image.isValid()) {
        g.drawImageWithin(cover.image, square.getX(), square.getY(), square.getWidth(),
                          square.getHeight(), juce::RectanglePlacement::centred);
    } else {
        g.setColour(colour.withAlpha(0.1f));
        g.fillRoundedRectangle(square.toFloat(), 4.0f);
        g.setColour(colour.withAlpha(0.6f));
        g.setFont(28.0f);
        g.drawText(juce::String::charToString(0x266B), square, juce::Justification::centred);
    }

    bounds.removeFromLeft(12);
    g.setColour(colour);
    g.setFont(16.0f);
    g.drawFittedText(getNameForRow(row), bounds, juce::Justification::centredLeft, 2, 0.9f);
}

juce::Image AlbumView::readCover(const std::string& path) {
    ID3Tag tag(path);
    std::unique_ptr<ID3_PictureFrame> picture(tag.getPicture());
    if (picture) {
        std::unique_ptr<char[]> data(picture->data);
        auto image = juce::ImageFileFormat::loadFrom(data.get(), picture->size);
        if (image.isValid())
            return image;
    }

    const auto folder = juce::File(juce::String(path)).getParentDirectory();
    for (const auto& file : folder.findChildFiles(juce::File::findFiles, false, "*.jpg;*.jpeg;*.png")) {
        const auto name = file.getFileNameWithoutExtension().toLowerCase();
        if (name == "cover" || name == "folder" || name == "front") {
            auto image = juce::ImageFileFormat::loadFrom(file);
            if (image.isValid())
                return image;
        }
    }
    return {};
}

void AlbumView::requestCover(int row, std::string path) {
    loader.addJob([view = juce::Component::SafePointer<AlbumView>(this),
                   version = generation, row, path = std::move(path)] {
        auto image = readCover(path);
        if (!image.isValid())
            return;
        const auto scale = 128.0f / juce::jmax(image.getWidth(), image.getHeight());
        if (scale < 1.0f)
            image = image.rescaled(juce::jmax(1, juce::roundToInt(image.getWidth() * scale)),
                                   juce::jmax(1, juce::roundToInt(image.getHeight() * scale)));
        juce::MessageManager::callAsync([view, version, row, image] {
            if (view != nullptr && view->generation == version) {
                view->covers[row].image = image;
                view->list.repaintRow(row);
            }
        });
    });
}

}
