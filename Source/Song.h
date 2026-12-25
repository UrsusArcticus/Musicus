#pragma once

#include <string>

using std::string;

namespace musicus {
    
class Song {
private:
    string song_name = "";
    string artist = "";
    string album = "";
    string track = "";
    string duration = "";
    string composer = "";
    string file = "";
    string uid = "";

public:
    string getSongName() const;
    void setSongName(string name);
    string getArtist() const;
    void setArtist(string _artist);
    string getAlbum() const;
    void setAlbum(string _album);
    string getTrack() const;
    void setTrack(string _track);
    string getDuration() const;
    void setDuration(string duration);
    string getComposer() const;
    void setComposer(string _composer);
    string getFile() const;
    void setFile(string _file);
    string getUid() const;
    void setUid(string _uid);
    int getTrackAsInt() const;
    bool operator<(const Song& other) const;
};

struct SongImage {
    char *data;
    int size;
};

enum SongStatus {
    NONE,
    PLAYING,
    PAUSED,
    STOPPED
};

}
