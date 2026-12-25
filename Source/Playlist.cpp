#include "Playlist.h"

#include <algorithm>
#include <utility>

namespace musicus {

Playlist::Playlist(std::string name) : name(std::move(name)), id(0) {}

const std::string& Playlist::getName() const {
    return name;
}

void Playlist::setName(std::string newName) {
    name = std::move(newName);
}

int Playlist::getId() const {
    return id;
}

void Playlist::setId(int newId) {
    id = newId;
}

void Playlist::addSong(Song* song) {
    if (song != nullptr && !hasSong(song)) {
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

bool Playlist::hasSong(Song* song) const {
    return song != nullptr && std::find(songs.begin(), songs.end(), song) != songs.end();
}

}
