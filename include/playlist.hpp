#pragma once
#include "track.hpp"
#include <vector>
#include <memory>
#include <string>

struct Playlist {
    std::string name;
    std::vector<Track> tracks;
    std::vector<std::shared_ptr<Playlist>> children;

    Playlist(const std::string& n) : name(n) {}
    
    void addTrack(const Track& t) {
        tracks.push_back(t);
    }
    void addChild(const std::shared_ptr<Playlist>& p) {
        children.push_back(p);
    }
};
