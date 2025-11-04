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
            if (!head) { cout << "(Antrian kosong)\n"; return; }
            cout << "Antrian (urutan):\n";
            Node* cur = head; int i = 1;
            while (cur) {
                cout << i++ << ". " << cur->data.title << " - " << cur->data.artist << " (" << cur->data.duration << ")\n";
                cur = cur->next;
            }
        }

        void saveToFile(const string& filename) const {
            ofstream fout(filename.c_str());
            if (!fout) { cout << "Gagal membuka file untuk menulis: " << filename << "\n"; return; }
            Node* cur = head;
            while (cur) {
                fout << cur->data.title << "|" << cur->data.artist << "|" << cur->data.duration << "\n";
                cur = cur->next;
            }
            fout.close();
            cout << "Tersimpan antrian ke " << filename << "\n";
        }

        void loadFromFile(const string& filename) {
            ifstream fin(filename.c_str());
            if (!fin) { cout << "Gagal membuka file untuk membaca: " << filename << "\n"; return; }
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
            if (!tail) { cout << "(Playlist kosong)\n"; return; }
            cout << "Playlist:\n";
            Node* cur = tail->next; int i = 1;
            do {
                cout << i++ << ". " << cur->data.title << " - " << cur->data.artist << " (" << cur->data.duration << ")\n";
                cur = cur->next;
            } while (cur != tail->next);
        }

        void saveToFile(const string& filename) const {
            ofstream fout(filename.c_str());
            if (!fout) { cout << "Gagal membuka file untuk menulis: " << filename << "\n"; return; }
            if (!tail) return;
            Node* cur = tail->next;
            do {
                fout << cur->data.title << "|" << cur->data.artist << "|" << cur->data.duration << "\n";
                cur = cur->next;
            } while (cur != tail->next);
            fout.close();
            cout << "Tersimpan playlist ke " << filename << "\n";
        }

        void loadFromFile(const string& filename) {
            ifstream fin(filename.c_str());
            if (!fin) { cout << "Gagal membuka file untuk membaca: " << filename << "\n"; return; }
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

        void enqueueAllTo(TrackQueue& q) const {
            if (!tail) return;
            Node* cur = tail->next;
            do { q.enqueue(cur->data); cur = cur->next; } while (cur != tail->next);
        }

        void search(const string& keyword) const {
            if (!tail) { cout << "(Playlist kosong)\n"; return; }
            cout << "Hasil pencarian untuk '" << keyword << "':\n";
            Node* cur = tail->next; int i = 1; bool found = false;
            do {
                if (cur->data.title.find(keyword) != string::npos || cur->data.artist.find(keyword) != string::npos) {
                    cout << i << ". " << cur->data.title << " - " << cur->data.artist << " (" << cur->data.duration << ")\n";
                    found = true;
                }
                cur = cur->next; ++i;
            } while (cur != tail->next);
            if (!found) cout << "(tidak ada hasil)\n";
        }

        int size() const {
            if (!tail) return 0;
            int cnt = 0;
            Node* cur = tail->next;
            do { ++cnt; cur = cur->next; } while (cur != tail->next);
            return cnt;
        }

        bool getByIndex(int idx, Track& out) const {
            if (!tail) return false;
            if (idx < 1) return false;
            Node* cur = tail->next;
            int i = 1;
            do {
                if (i == idx) { out = cur->data; return true; }
                cur = cur->next; ++i;
            } while (cur != tail->next);
            return false;
        }

        bool removeByIndex(int idx) {
            if (!tail) return false;
            int n = size();
            if (idx < 1 || idx > n) return false;
            Node* cur = tail->next;
            Node* prev = tail;
            int i = 1;
            while (i < idx) { prev = cur; cur = cur->next; ++i; }
            if (cur == prev) { delete cur; tail = nullptr; return true; }
            prev->next = cur->next;
            if (cur == tail) tail = prev;
            delete cur;
            return true;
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
            if (sz == 0) { cout << "(Tidak ada riwayat)\n"; return; }
            cout << "Riwayat putar (terbaru terakhir):\n";
            for (size_t i = 0;i < sz;++i) { cout << i + 1 << ". " << arr[i].title << " - " << arr[i].artist << " (" << arr[i].duration << ")\n"; }
        }

        void clear() { delete[] arr; arr = nullptr; sz = 0; cap = 0; }
    };

    // Helper to prompt user for track data
    Track promptTrack() {
        string t, a, d;
        cout << "Judul: "; getline(cin, t);
        cout << "Artis: "; getline(cin, a);
        cout << "Durasi: "; getline(cin, d);
        return Track(t, a, d);
    }

    void printHelp() {
        cout << "Perintah:\n"
            << "  help                - tampilkan bantuan ini\n"
            << "  add_playlist        - tambahkan lagu ke playlist (input: Judul, Artis, Durasi)\n"
            << "  show_playlist       - tampilkan isi playlist\n"
            << "  remove_playlist     - hapus lagu dari playlist (pilih nomor)\n"
            << "  enqueue_from_playlist - tambahkan lagu dari playlist ke antrian (pilih nomor)\n"
            << "  enqueue             - tambahkan lagu ke antrian (input: Judul, Artis, Durasi)\n"
            << "  show_queue          - tampilkan antrian lagu\n"
            << "  play_next           - mainkan lagu berikutnya dari antrian\n"
            << "  play_playlist       - pilih dan mainkan lagu langsung dari playlist\n"
            << "  show_history        - tampilkan riwayat pemutaran\n"
            << "  save_playlist FILE  - simpan playlist ke file\n"
            << "  load_playlist FILE  - muat playlist dari file\n"
            << "  save_queue FILE     - simpan antrian ke file\n"
            << "  load_queue FILE     - muat antrian dari file\n"
            << "  clear_queue         - kosongkan antrian\n"
            << "  clear_playlist      - kosongkan playlist\n"
            << "  clear_history       - kosongkan riwayat pemutaran\n"
            << "  enqueue_all         - masukkan seluruh playlist ke antrian\n"
            << "  search_playlist KEY - cari lagu di playlist berdasarkan kata kunci\n"
            << "  current             - tampilkan lagu yang terakhir diputar\n"
            << "  repeat              - putar ulang lagu terakhir (ditambahkan ke riwayat)\n"
            << "  loop_playlist       - toggle: bila ON, kosongnya antrian otomatis mengisi dari playlist\n"
            << "  exit                - keluar\n";
    }

    // Helper: show playlist and let user pick 1-based index (0 = cancel)
    int pickFromPlaylist(const CircularPlaylist& pl) {
        int n = pl.size();
        if (n == 0) { cout << "Playlist kosong.\n"; return 0; }
        pl.show();
        cout << "Pilih nomor (0 untuk batal): ";
        string s; getline(cin, s);
        if (s.empty()) return 0;
        try {
            int v = stoi(s);
            if (v < 0 || v > n) { cout << "Pilihan tidak valid.\n"; return 0; }
            return v;
        }
        catch (...) {
            cout << "Input bukan angka.\n"; return 0;
        }
    }

    int main() {
        CircularPlaylist playlist;
        TrackQueue queue;
        PlayHistory history;
        Track currentTrack;
        bool hasCurrent = false;
        bool loopPlaylist = false;

        cout << "Simple CLI Music Bot (tanpa library eksternal)\nKetik 'help' untuk daftar perintah.\n";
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
                cout << "Ditambahkan: " << t.title << "\n";

            }
            else if (line == "show_playlist") {
                playlist.show();

            }
            else if (line == "remove_playlist") {
                int sel = pickFromPlaylist(playlist);
                if (sel > 0) {
                    if (playlist.removeByIndex(sel)) cout << "Terhapus.\n";
                    else cout << "Gagal menghapus.\n";
                }

            }
            else if (line == "enqueue_from_playlist") {
                int sel = pickFromPlaylist(playlist);
                if (sel > 0) {
                    Track t;
                    if (playlist.getByIndex(sel, t)) {
                        queue.enqueue(t);
                        cout << "Dimasukkan ke antrian: " << t.title << "\n";
                    }
                }

            }
            else if (line == "play_playlist") {
                int sel = pickFromPlaylist(playlist);
                if (sel > 0) {
                    Track t;
                    if (playlist.getByIndex(sel, t)) {
                        cout << "Now playing: " << t.title << " - " << t.artist << " (" << t.duration << ")\n";
                        history.push(t);
                        currentTrack = t; hasCurrent = true;
                    }
                }

            }
            else if (line == "enqueue") {
                cout << "Tambah lagu ke antrian:\n";
                Track t = promptTrack();
                queue.enqueue(t);
                cout << "Dimasukkan: " << t.title << "\n";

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
                            cout << "Antrian kosong.\n";
                        }
                    }
                    else {
                        cout << "Antrian kosong.\n";
                    }
                }

            }
            else if (line == "show_history") {
                history.show();

            }
            else if (line.rfind("save_playlist", 0) == 0) {
                string fname;
                if (line.size() > 13) { fname = line.substr(13); while (!fname.empty() && fname[0] == ' ') fname.erase(0, 1); }
                if (fname.empty()) cout << "Usage: save_playlist FILE\n";
                else playlist.saveToFile(fname);

            }
            else if (line.rfind("load_playlist", 0) == 0) {
                string fname;
                if (line.size() > 13) { fname = line.substr(13); while (!fname.empty() && fname[0] == ' ') fname.erase(0, 1); }
                if (fname.empty()) cout << "Usage: load_playlist FILE\n";
                else playlist.loadFromFile(fname);

            }
            else if (line.rfind("save_queue", 0) == 0) {
                string fname;
                if (line.size() > 10) { fname = line.substr(10); while (!fname.empty() && fname[0] == ' ') fname.erase(0, 1); }
                if (fname.empty()) cout << "Usage: save_queue FILE\n";
                else queue.saveToFile(fname);

            }
            else if (line.rfind("load_queue", 0) == 0) {
                string fname;
                if (line.size() > 10) { fname = line.substr(10); while (!fname.empty() && fname[0] == ' ') fname.erase(0, 1); }
                if (fname.empty()) cout << "Usage: load_queue FILE\n";
                else queue.loadFromFile(fname);

            }
            else if (line == "clear_queue") {
                queue.clear(); cout << "Antrian dikosongkan.\n";

            }
            else if (line == "clear_playlist") {
                playlist.clear(); cout << "Playlist dikosongkan.\n";

            }
            else if (line == "clear_history") {
                history.clear(); cout << "Riwayat dikosongkan.\n";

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
                if (hasCurrent) { cout << "Mengulang: " << currentTrack.title << " - " << currentTrack.artist << " (" << currentTrack.duration << ")\n"; history.push(currentTrack); }
                else cout << "Tidak ada lagu untuk diulang.\n";

            }
            else if (line == "loop_playlist") {
                loopPlaylist = !loopPlaylist; cout << "Loop playlist " << (loopPlaylist ? "ON" : "OFF") << "\n";

            }
            else if (line == "exit") {
                break;

            }
            else {
                cout << "Perintah tidak dikenal. Ketik 'help' untuk daftar perintah.\n";
            }
        }

        cout << "Sampai jumpa.\n";
        return 0;
    }
            else playlist.loadFromFile(fname);
}
        else if (line == "exit") {
            break;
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
            queue.clear(); cout << "Queue cleared.\n";
        }
        else if (line == "clear_playlist") {
            playlist.clear(); cout << "Playlist cleared.\n";
        }
        else if (line == "clear_history") {
            history.clear(); cout << "History cleared.\n";
        }
        else if (line == "enqueue_all") {
            playlist.enqueueAllTo(queue); cout << "Enqueued entire playlist to queue.\n";
        }
        else if (line.rfind("search_playlist", 0) == 0) {
            string key;
            if (line.size() > 15) { key = line.substr(15); while (!key.empty() && key[0] == ' ') key.erase(0, 1); }
            if (key.empty()) cout << "Usage: search_playlist KEY\n";
            else playlist.search(key);
        }
        else if (line == "current") {
            if (hasCurrent) cout << "Current: " << currentTrack.title << " - " << currentTrack.artist << " (" << currentTrack.duration << ")\n";
            else cout << "No track has been played yet.\n";
        }
        else if (line == "repeat") {
            if (hasCurrent) { cout << "Replaying: " << currentTrack.title << " - " << currentTrack.artist << " (" << currentTrack.duration << ")\n"; history.push(currentTrack); }
            else cout << "No track to repeat.\n";
        }
        else if (line == "loop_playlist") {
            loopPlaylist = !loopPlaylist; cout << "Loop playlist " << (loopPlaylist ? "ON" : "OFF") << "\n";
        }
        else {
            cout << "Unknown command. Type 'help' for list.\n";
        }
    }

    cout << "Goodbye.\n";
    return 0;
}
