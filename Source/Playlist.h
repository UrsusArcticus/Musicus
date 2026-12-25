#pragma once

#include <string>
#include <vector>
#include "Song.h"

namespace musicus {

// A playlist stores non-owning pointers; Songs must outlive the Playlist.
class Playlist {
public:
    explicit Playlist(std::string name = "Untitled Playlist");

    const std::string& getName() const;
    void setName(std::string name);
    int getId() const;
    void setId(int id);
    void addSong(Song* song);
    bool removeSong(Song* song);
    void clear();
    std::size_t getSongCount() const;
    Song* getSongAt(std::size_t index) const;
    const std::vector<Song*>& getSongs() const;
    bool hasSong(Song* s) const;
private:
    std::string name;
    int id;
    std::vector<Song*> songs;
};

}
