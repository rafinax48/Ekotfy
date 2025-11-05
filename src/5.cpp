// Simple CLI music-bot-like program
// Features:
// - Queue (singly linked list) for upcoming tracks
// - Playlist (circular linked list)
// - Play history (dynamic array)
// Only uses <iostream>, <string>, <fstream>

#include <iostream>
#include <string>
#include <fstream>

using namespace std;

struct Track {
    string title;
    string artist;
    string duration; // free-form (e.g., 3:45)
    Track() {}
    Track(const string& t, const string& a, const string& d) : title(t), artist(a), duration(d) {}
};

// Singly linked queue for upcoming tracks
class TrackQueue {
    struct Node {
        Track data;
        Node* next;
        Node(const Track& t) : data(t), next(nullptr) {}
    } *head, * tail;

public:
    TrackQueue() : head(nullptr), tail(nullptr) {}
    ~TrackQueue() { clear(); }

    void enqueue(const Track& t) {
        Node* n = new Node(t);
        if (!tail) { head = tail = n; }
        else { tail->next = n; tail = n; }
    }

    bool dequeue(Track& out) {
        if (!head) return false;
        Node* cur = head;
        out = cur->data;
        head = head->next;
        if (!head) tail = nullptr;
        delete cur;
        return true;
    }

    bool isEmpty() const { return head == nullptr; }

    void show() const {
        if (!head) { cout << "(Queue is empty)\n"; return; }
        cout << "Upcoming queue:\n";
        Node* cur = head; int i = 1;
        while (cur) {
            cout << i++ << ". " << cur->data.title << " - " << cur->data.artist << " (" << cur->data.duration << ")\n";
            cur = cur->next;
        }
    }

    void saveToFile(const string& filename) const {
        ofstream fout(filename.c_str());
        if (!fout) { cout << "Failed to open file for writing: " << filename << "\n"; return; }
        Node* cur = head;
        while (cur) {
            fout << cur->data.title << "|" << cur->data.artist << "|" << cur->data.duration << "\n";
            cur = cur->next;
        }
        fout.close();
        cout << "Saved queue to " << filename << "\n";
    }

    void loadFromFile(const string& filename) {
        ifstream fin(filename.c_str());
        if (!fin) { cout << "Failed to open file for reading: " << filename << "\n"; return; }
        clear();
        string line;
        while (getline(fin, line)) {
            if (line.empty()) continue;
            size_t p1 = line.find('|');
            size_t p2 = (p1 == string::npos) ? string::npos : line.find('|', p1 + 1);
            string t, a, d;
            if (p1 != string::npos && p2 != string::npos) {
                t = line.substr(0, p1);
                a = line.substr(p1 + 1, p2 - p1 - 1);
                d = line.substr(p2 + 1);
            }
            else {
                t = line; a = "Unknown"; d = "0:00";
            }
            enqueue(Track(t, a, d));
        }
        fin.close();
        cout << "Loaded queue from " << filename << "\n";
    }

    void clear() {
        Node* cur = head;
        while (cur) { Node* nxt = cur->next; delete cur; cur = nxt; }
        head = tail = nullptr;
    }
};

// Circular linked list for playlist
class CircularPlaylist {
    struct Node {
        Track data;
        Node* next;
        Node(const Track& t) : data(t), next(nullptr) {}
    } *tail; // tail->next is head

public:
    CircularPlaylist() : tail(nullptr) {}
    ~CircularPlaylist() { clear(); }

    void add(const Track& t) {
        Node* n = new Node(t);
        if (!tail) {
            tail = n; n->next = n;
        }
        else {
            n->next = tail->next; // head
            tail->next = n;
            tail = n;
        }
    }

    // return number of items in playlist
    int size() const {
        if (!tail) return 0;
        int cnt = 0;
        Node* cur = tail->next;
        do { ++cnt; cur = cur->next; } while (cur != tail->next);
        return cnt;
    }

    // get item by zero-based index
    bool getByIndex(int idx, Track& out) const {
        if (!tail || idx < 0) return false;
        int i = 0;
        Node* cur = tail->next;
        do {
            if (i == idx) { out = cur->data; return true; }
            ++i; cur = cur->next;
        } while (cur != tail->next);
        return false;
    }

    // remove by zero-based index
    bool removeByIndex(int idx) {
        if (!tail || idx < 0) return false;
        Node* cur = tail->next;
        Node* prev = tail;
        int i = 0;
        do {
            if (i == idx) {
                if (cur == prev) { // only one
                    delete cur; tail = nullptr; return true;
                }
                prev->next = cur->next;
                if (cur == tail) tail = prev;
                delete cur;
                return true;
            }
            prev = cur; cur = cur->next; ++i;
        } while (cur != tail->next);
        return false;
    }

    bool removeByTitle(const string& title) {
        if (!tail) return false;
        Node* cur = tail->next; // head
        Node* prev = tail;
        do {
            if (cur->data.title == title) {
                if (cur == prev) { // only one node
                    delete cur; tail = nullptr; return true;
                }
                prev->next = cur->next;
                if (cur == tail) tail = prev;
                delete cur;
                return true;
            }
            prev = cur; cur = cur->next;
        } while (cur != tail->next);
        return false;
    }

    bool findByTitle(const string& title, Track& out) const {
        if (!tail) return false;
        Node* cur = tail->next;
        do {
            if (cur->data.title == title) { out = cur->data; return true; }
            cur = cur->next;
        } while (cur != tail->next);
        return false;
    }

    void show() const {
        if (!tail) { cout << "(Playlist is empty)\n"; return; }
        cout << "Playlist:\n";
        Node* cur = tail->next; int i = 1;
        do {
            cout << i++ << ". " << cur->data.title << " - " << cur->data.artist << " (" << cur->data.duration << ")\n";
            cur = cur->next;
        } while (cur != tail->next);
    }

    void saveToFile(const string& filename) const {
        ofstream fout(filename.c_str());
        if (!fout) { cout << "Failed to open file for writing: " << filename << "\n"; return; }
        if (!tail) return;
        Node* cur = tail->next;
        do {
            // store as title|artist|duration per line
            fout << cur->data.title << "|" << cur->data.artist << "|" << cur->data.duration << "\n";
            cur = cur->next;
        } while (cur != tail->next);
        fout.close();
        cout << "Saved playlist to " << filename << "\n";
    }

    void loadFromFile(const string& filename) {
        ifstream fin(filename.c_str());
        if (!fin) { cout << "Failed to open file for reading: " << filename << "\n"; return; }
        clear();
        string line;
        while (getline(fin, line)) {
            if (line.empty()) continue;
            size_t p1 = line.find('|');
            size_t p2 = (p1 == string::npos) ? string::npos : line.find('|', p1 + 1);
            string t, a, d;
            if (p1 != string::npos && p2 != string::npos) {
                t = line.substr(0, p1);
                a = line.substr(p1 + 1, p2 - p1 - 1);
                d = line.substr(p2 + 1);
            }
            else {
                t = line; a = "Unknown"; d = "0:00";
            }
            add(Track(t, a, d));
        }
        fin.close();
        cout << "Loaded playlist from " << filename << "\n";
    }

    void clear() {
        if (!tail) return;
        Node* head = tail->next;
        Node* cur = head->next;
        while (cur != head) { Node* nxt = cur->next; delete cur; cur = nxt; }
        delete head;
        tail = nullptr;
    }

    // enqueue all playlist items into a queue in playlist order
    void enqueueAllTo(TrackQueue& q) const {
        if (!tail) return;
        Node* cur = tail->next;
        do {
            q.enqueue(cur->data);
            cur = cur->next;
        } while (cur != tail->next);
    }

    // search playlist by substring in title or artist and print matches
    void search(const string& keyword) const {
        if (!tail) { cout << "(Playlist is empty)\n"; return; }
        cout << "Search results for '" << keyword << "':\n";
        Node* cur = tail->next; int i = 1; bool found = false;
        do {
            if (cur->data.title.find(keyword) != string::npos || cur->data.artist.find(keyword) != string::npos) {
                cout << i << ". " << cur->data.title << " - " << cur->data.artist << " (" << cur->data.duration << ")\n";
                found = true;
            }
            cur = cur->next; ++i;
        } while (cur != tail->next);
        if (!found) cout << "(no matches)\n";
    }
};

// Dynamic array for play history
class PlayHistory {
    Track* arr;
    size_t sz;
    size_t cap;

    void grow() {
        size_t ncap = (cap == 0) ? 4 : cap * 2;
        Track* narr = new Track[ncap];
        for (size_t i = 0;i < sz;++i) narr[i] = arr[i];
        delete[] arr;
        arr = narr; cap = ncap;
    }

public:
    PlayHistory() : arr(nullptr), sz(0), cap(0) {}
    ~PlayHistory() { delete[] arr; }

    void push(const Track& t) { if (sz == cap) grow(); arr[sz++] = t; }

    void show() const {
        if (sz == 0) { cout << "(No play history)\n"; return; }
        cout << "Play history (most recent last):\n";
        for (size_t i = 0;i < sz;++i) { cout << i + 1 << ". " << arr[i].title << " - " << arr[i].artist << " (" << arr[i].duration << ")\n"; }
    }

    void clear() { delete[] arr; arr = nullptr; sz = 0; cap = 0; }
};

// Helper to prompt user for track data
Track promptTrack() {
    string t, a, d;
    cout << "Title: "; getline(cin, t);
    cout << "Artist: "; getline(cin, a);
    cout << "Duration: "; getline(cin, d);
    return Track(t, a, d);
}

void printHelp() {
    cout << "Perintah (ketik lalu tekan Enter):\n"
        << "  help                    - tampilkan bantuan ini\n"
        << "  add_playlist            - tambah lagu ke playlist (akan diminta Title/Artist/Duration)\n"
        << "  show_playlist           - tampilkan playlist\n"
        << "  play_playlist           - pilih dan mainkan lagu dari playlist (menu)\n"
        << "  remove_playlist         - hapus lagu dari playlist dengan memasukkan judul\n"
        << "  remove_playlist_menu    - hapus lagu dari playlist lewat menu pilihan\n"
        << "  enqueue_playlist        - pilih dan tambahkan lagu dari playlist ke antrian (menu)\n"
        << "  enqueue                 - tambah lagu ke antrian (akan diminta Title/Artist/Duration)\n"
        << "  show_queue              - tampilkan antrian lagu\n"
        << "  play_next               - mainkan lagu berikutnya dari antrian\n"
        << "  show_history            - tampilkan riwayat putar\n"
        << "  save_playlist FILENAME  - simpan playlist ke file\n"
        << "  load_playlist FILENAME  - muat playlist dari file\n"
        << "  save_queue FILENAME     - simpan antrian ke file\n"
        << "  load_queue FILENAME     - muat antrian dari file\n"
        << "  clear_queue             - kosongkan antrian\n"
        << "  clear_playlist          - kosongkan playlist\n"
        << "  clear_history           - hapus riwayat putar\n"
        << "  enqueue_all             - tambahkan seluruh playlist ke antrian\n"
        << "  search_playlist KEY     - cari lagu di playlist (judul/artis)\n"
        << "  current                 - tampilkan lagu terakhir yang diputar\n"
        << "  repeat                  - putar ulang lagu terakhir (ditambahkan ke riwayat)\n"
        << "  loop_playlist           - toggle (ON/OFF) refill antrian dari playlist saat kosong\n"
        << "  exit                    - keluar\n";
}

int main() {
    CircularPlaylist playlist;
    TrackQueue queue;
    PlayHistory history;
    Track currentTrack;
    bool hasCurrent = false;
    bool loopPlaylist = false;

    cout << "Simple CLI Music Bot (no external libraries)\nKetik 'help' untuk daftar perintah.\n";
    string line;
    while (true) {
        cout << "> ";
        if (!getline(cin, line)) break;
        if (line.empty()) continue;

        if (line == "help") {
            printHelp();

        }
        else if (line == "add_playlist") {
            cout << "Tambah lagu ke playlist:\n";
            Track t = promptTrack();
            playlist.add(t);
            cout << "Ditambahkan ke playlist: " << t.title << "\n";

        }
        else if (line == "show_playlist") {
            playlist.show();

        }
        else if (line == "play_playlist") {
            int n = playlist.size();
            if (n == 0) { cout << "Playlist kosong.\n"; }
            else {
                playlist.show();
                cout << "Masukkan nomor lagu yang ingin diputar: ";
                string s; getline(cin, s);
                int choice = 0;
                try { choice = stoi(s); }
                catch (...) { choice = 0; }
                if (choice <= 0 || choice > n) { cout << "Pilihan tidak valid.\n"; }
                else {
                    Track t;
                    if (playlist.getByIndex(choice - 1, t)) {
                        cout << "Now playing: " << t.title << " - " << t.artist << " (" << t.duration << ")\n";
                        history.push(t);
                        currentTrack = t; hasCurrent = true;
                    }
                }
            }

        }
        else if (line == "remove_playlist") {
            cout << "Masukkan judul untuk dihapus: ";
            string title; getline(cin, title);
            if (playlist.removeByTitle(title)) cout << "Menghapus '" << title << "' dari playlist.\n";
            else cout << "Track tidak ditemukan di playlist.\n";

        }
        else if (line == "remove_playlist_menu") {
            int n = playlist.size();
            if (n == 0) { cout << "Playlist kosong.\n"; }
            else {
                playlist.show();
                cout << "Masukkan nomor lagu yang ingin dihapus: ";
                string s; getline(cin, s);
                int choice = 0;
                try { choice = stoi(s); }
                catch (...) { choice = 0; }
                if (choice <= 0 || choice > n) cout << "Pilihan tidak valid.\n";
                else if (playlist.removeByIndex(choice - 1)) cout << "Dihapus.\n";
                else cout << "Gagal menghapus.\n";
            }

        }
        else if (line == "enqueue_playlist") {
            int n = playlist.size();
            if (n == 0) { cout << "Playlist kosong.\n"; }
            else {
                playlist.show();
                cout << "Masukkan nomor lagu yang ingin dimasukkan ke antrian: ";
                string s; getline(cin, s);
                int choice = 0;
                try { choice = stoi(s); }
                catch (...) { choice = 0; }
                if (choice <= 0 || choice > n) cout << "Pilihan tidak valid.\n";
                else {
                    Track t;
                    if (playlist.getByIndex(choice - 1, t)) {
                        queue.enqueue(t);
                        cout << "Ditambahkan ke antrian: " << t.title << "\n";
                    }
                }
            }

        }
        else if (line == "enqueue") {
            cout << "Tambah lagu ke antrian:\n";
            Track t = promptTrack();
            queue.enqueue(t);
            cout << "Enqueued: " << t.title << "\n";

        }
        else if (line == "show_queue") {
            queue.show();

        }
        else if (line == "play_next") {
            Track t;
            if (queue.dequeue(t)) {
                cout << "Now playing: " << t.title << " - " << t.artist << " (" << t.duration << ")\n";
                history.push(t);
                currentTrack = t; hasCurrent = true;
            }
            else {
                if (loopPlaylist) {
                    playlist.enqueueAllTo(queue);
                    if (queue.dequeue(t)) {
                        cout << "Now playing: " << t.title << " - " << t.artist << " (" << t.duration << ")\n";
                        history.push(t);
                        currentTrack = t; hasCurrent = true;
                    }
                    else {
                        cout << "Queue kosong.\n";
                    }
                }
                else {
                    cout << "Queue kosong.\n";
                }
            }

        }
        else if (line == "show_history") {
            history.show();

        }
        else if (line.rfind("save_playlist", 0) == 0) {
            string fname;
            if (line.size() > 13) { fname = line.substr(13); while (!fname.empty() && fname[0] == ' ') fname.erase(0, 1); }
            if (fname.empty()) { cout << "Usage: save_playlist FILENAME\n"; }
            else playlist.saveToFile(fname);

        }
        else if (line.rfind("load_playlist", 0) == 0) {
            string fname;
            if (line.size() > 13) { fname = line.substr(13); while (!fname.empty() && fname[0] == ' ') fname.erase(0, 1); }
            if (fname.empty()) { cout << "Usage: load_playlist FILENAME\n"; }
            else playlist.loadFromFile(fname);

        }
        else if (line.rfind("save_queue", 0) == 0) {
            string fname;
            if (line.size() > 10) { fname = line.substr(10); while (!fname.empty() && fname[0] == ' ') fname.erase(0, 1); }
            if (fname.empty()) { cout << "Usage: save_queue FILENAME\n"; }
            else queue.saveToFile(fname);

        }
        else if (line.rfind("load_queue", 0) == 0) {
            string fname;
            if (line.size() > 10) { fname = line.substr(10); while (!fname.empty() && fname[0] == ' ') fname.erase(0, 1); }
            if (fname.empty()) { cout << "Usage: load_queue FILENAME\n"; }
            else queue.loadFromFile(fname);

        }
        else if (line == "clear_queue") {
            queue.clear(); cout << "Queue dikosongkan.\n";

        }
        else if (line == "clear_playlist") {
            playlist.clear(); cout << "Playlist dikosongkan.\n";

        }
        else if (line == "clear_history") {
            history.clear(); cout << "History dikosongkan.\n";

        }
        else if (line == "enqueue_all") {
            playlist.enqueueAllTo(queue); cout << "Seluruh playlist dimasukkan ke antrian.\n";

        }
        else if (line.rfind("search_playlist", 0) == 0) {
            string key;
            if (line.size() > 15) { key = line.substr(15); while (!key.empty() && key[0] == ' ') key.erase(0, 1); }
            if (key.empty()) cout << "Usage: search_playlist KEY\n";
            else playlist.search(key);

        }
        else if (line == "current") {
            if (hasCurrent) cout << "Current: " << currentTrack.title << " - " << currentTrack.artist << " (" << currentTrack.duration << ")\n";
            else cout << "Belum ada lagu yang diputar.\n";

        }
        else if (line == "repeat") {
            if (hasCurrent) { cout << "Replaying: " << currentTrack.title << " - " << currentTrack.artist << " (" << currentTrack.duration << ")\n"; history.push(currentTrack); }
            else cout << "Tidak ada lagu untuk diulang.\n";

        }
        else if (line == "loop_playlist") {
            loopPlaylist = !loopPlaylist; cout << "Loop playlist " << (loopPlaylist ? "ON" : "OFF") << "\n";

        }
        else if (line == "exit") {
            break;

        }
        else {
            cout << "Perintah tidak dikenal. Ketik 'help' untuk daftar.\n";
        }
    }

    cout << "Sampai jumpa.\n";
    return 0;
}