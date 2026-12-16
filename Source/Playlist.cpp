#include "Playlist.h"

#include <algorithm>
#include <utility>

namespace musicus {

Playlist::Playlist(std::string name) : name(std::move(name)) {}

const std::string& Playlist::getName() const {
    return name;
}

void Playlist::setName(std::string newName) {
    name = std::move(newName);
}

void Playlist::addSong(Song* song) {
    if (song != nullptr) {
        songs.push_back(song);
    }
}

bool Playlist::removeSong(Song* song) {
    const auto it = std::find(songs.begin(), songs.end(), song);
    if (it == songs.end()) {
        return false;
    }
    songs.erase(it);
    return true;
}

void Playlist::clear() {
    songs.clear();
}

std::size_t Playlist::getSongCount() const {
    return songs.size();
}

Song* Playlist::getSongAt(std::size_t index) const {
    return index < songs.size() ? songs[index] : nullptr;
}

const std::vector<Song*>& Playlist::getSongs() const {
    return songs;
}

}
