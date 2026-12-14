/*
  ==============================================================================

    Config.h
    Created: 2 Mar 2026 12:33:46am
    Author:  Philipp Otte

  ==============================================================================
*/

#pragma once

#include <string>

using namespace std;

namespace musicus {

class Config {
    string config_file;
    string library_path = "";
    string window_state = "";
public:
    Config();
    string getLibraryPath();
    void setLibraryPath(string library_path);
    string getWindowState();
    void setWindowState(string window_state);
    bool loadConfig();
    void saveConfig();
    bool libraryExists();
};

}
