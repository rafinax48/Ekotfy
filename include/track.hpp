#pragma once
#include <string>

struct Track {
    int id;
    std::string title;
    int duration_seconds;

    // Konstruktor
    Track() : id(0), title(""), duration_seconds(0) {}
    Track(int i, const std::string& t, int d) : id(i), title(t), duration_seconds(d) {}
};
