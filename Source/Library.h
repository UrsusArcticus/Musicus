#pragma once

#include <vector>
#include <functional>
#include "Artist.h"
#include "Playlist.h"

namespace musicus {

    enum LibraryStatus {
        EMPTY,
        LOADING,
        MODIFIED,
        LOADED
    };
    
    class Library {
    private:
        string root_directory;
        vector<Artist*>* artists;
        vector<Playlist*>* playlists;
        LibraryStatus status = LibraryStatus::EMPTY;
        Artist* selectedArtist = nullptr;
        Album* selectedAlbum = nullptr;
        Song* selectedSong = nullptr;
        void(*libraryReadyHandler)();
        void(*libraryLoadingHandler)();
        std::function<void()> artistSelectedHandler;
        std::function<void()> albumSelectedHandler;
        std::function<void(Song*)> songSelectedHandler;
        std::function<double(string)> durationRequestHandler;
        std::function<void()> playlistsChangedHandler;

        Song* createSongFromFile(string);
        void addSong(Song*);
        void readTagAndStore(Song*);

    public:
        Library();

        void addSongToPlaylist(int playlistId, Song* song);
        void createPlaylist(string name);

        string getAlbumNameAt(int);
        int getArtistCount();
        string getArtistNameAt(int);
        LibraryStatus getLibraryStatus();
        Playlist* getPlaylist(int id);
        vector<Playlist*>* getPlaylists() const;
        Album* getSelectedAlbum() const;
        Artist* getSelectedArtist() const;
        Song* getSelectedSong() const;
        string getSongDurationAt(int);
        string getSongNameAt(int);
        Song* getSongOfSelectedAlbumAt(int);
        string getSongTrackAt(int);

        bool hasPlaylists() const;
        bool hasSelectedAlbum();
        bool hasSelectedArtist();
        bool hasSelectedSong();
        bool hasSongInAnyPlaylist(Song* song);

        bool initializeNewLibrary(string root_directory);
        bool loadLibrary(string root_directory);
        SongImage loadSongImage(Song *);

        void onAlbumSelect(std::function<void()> handler);
        void onArtistSelect(std::function<void()> handler);
        void onSongSelect(std::function<void(Song*)> handler);

        bool saveLibrary();

        void selectAlbumAt(int);
        void selectArtistAt(int);
        void selectSong(Song* song);
        void selectSongAt(int);

        void setDurationRequestHandler(std::function<double(string)> handler);
        void setLibraryLoadingEventHandler(void(*handler)());
        void setLibraryReadyEventHandler(void(*handler)());
        void setPlaylistsChangedHandler(std::function<void()> handler);

        void sortLibrary();

    };
}
