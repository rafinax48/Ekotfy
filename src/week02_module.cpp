// src/week02_module.cpp
// Week 2 — Perpustakaan Statik / Array Statis (versi panjang, Bahasa Indonesia)
// Hanya include <iostream> dan <string>
// Gaya: C++ dasar (fixed arrays, pointer, new/delete, loops), tidak memakai STL lain.

#include <iostream>
#include <string>

using std::string;
using std::cout;
using std::endl;

struct LaguS {
    int id;
    string judul;
    int durasi_detik;

    LaguS() : id(0), judul(""), durasi_detik(0) {}
    LaguS(int i, const string& j, int d) : id(i), judul(j), durasi_detik(d) {}
};

class PerpustakaanStatis {
public:
    static const int KAPASITAS = 200;

    LaguS arr[KAPASITAS];
    int jumlah;

    PerpustakaanStatis() : jumlah(0) {}

    bool tambahLagu(const LaguS& l) {
        if (jumlah >= KAPASITAS) return false;
        arr[jumlah++] = l;
        return true;
    }

    bool hapusLaguById(int id) {
        for (int i = 0; i < jumlah; ++i) {
            if (arr[i].id == id) {
                // shift left
                for (int j = i; j < jumlah - 1; ++j) arr[j] = arr[j + 1];
                jumlah--;
                return true;
            }
        }
        return false;
    }

    int cariIndexByJudul(const string& judul) const {
        for (int i = 0; i < jumlah; ++i) {
            if (arr[i].judul == judul) return i;
        }
        return -1;
    }

    int cariIndexById(int id) const {
        for (int i = 0; i < jumlah; ++i) {
            if (arr[i].id == id) return i;
        }
        return -1;
    }

    void tampilkanSemua() const {
        cout << "Perpustakaan (" << jumlah << " / " << KAPASITAS << ") :" << endl;
        for (int i = 0; i < jumlah; ++i) {
            cout << " [" << arr[i].id << "] " << arr[i].judul << " (" << arr[i].durasi_detik << "s)" << endl;
        }
    }

    void balikUrutan() {
        int i = 0, j = jumlah - 1;
        while (i < j) {
            LaguS tmp = arr[i];
            arr[i] = arr[j];
            arr[j] = tmp;
            ++i; --j;
        }
    }

    void urutkanBerdasarJudul() {
        if (jumlah <= 1) return;
        for (int a = 0; a < jumlah - 1; ++a) {
            for (int b = 0; b < jumlah - 1 - a; ++b) {
                if (arr[b].judul > arr[b + 1].judul) {
                    LaguS tmp = arr[b];
                    arr[b] = arr[b + 1];
                    arr[b + 1] = tmp;
                }
            }
        }
    }

    void urutkanBerdasarDurasi() {
        if (jumlah <= 1) return;
        for (int a = 0; a < jumlah - 1; ++a) {
            for (int b = 0; b < jumlah - 1 - a; ++b) {
                if (arr[b].durasi_detik > arr[b + 1].durasi_detik) {
                    LaguS tmp = arr[b];
                    arr[b] = arr[b + 1];
                    arr[b + 1] = tmp;
                }
            }
        }
    }

    void tampilkanDurasiLebihDari(int ambangDetik) const {
        cout << "Lagu dengan durasi >= " << ambangDetik << " detik:" << endl;
        bool ada = false;
        for (int i = 0; i < jumlah; ++i) {
            if (arr[i].durasi_detik >= ambangDetik) {
                cout << " [" << arr[i].id << "] " << arr[i].judul << " (" << arr[i].durasi_detik << "s)" << endl;
                ada = true;
            }
        }
        if (!ada) cout << " - Tidak ada lagu memenuhi kriteria." << endl;
    }

    int bulkTambahDariCSVString(const string& s) {
        int ditambahkan = 0;
        int pos = 0;
        int len = (int)s.size();
        while (pos < len) {
            // cari sampai semicolon atau akhir
            int semi = pos;
            while (semi < len && s[semi] != ';') ++semi;
            string field = s.substr(pos, semi - pos); // misal "1,SongA,210"
            if (field.size() > 0) {
                // parse tiga bagian: id, judul, durasi
                int p1 = 0;
                int lfield = (int)field.size();
                // cari first comma
                int c1 = -1, c2 = -1;
                for (int i = 0; i < lfield; ++i) {
                    if (field[i] == ',') { if (c1 == -1) c1 = i; else if (c2 == -1) { c2 = i; break; } }
                }
                if (c1 != -1 && c2 != -1) {
                    string idstr = field.substr(0, c1);
                    string judul = field.substr(c1 + 1, c2 - (c1 + 1));
                    string durstr = field.substr(c2 + 1);
                    // trim spasi di sekeliling (sederhana)
                    while (idstr.size() > 0 && idstr.front() == ' ') idstr.erase(0,1);
                    while (idstr.size() > 0 && idstr.back() == ' ') idstr.erase(idstr.size()-1,1);
                    while (judul.size() > 0 && judul.front() == ' ') judul.erase(0,1);
                    while (judul.size() > 0 && judul.back() == ' ') judul.erase(judul.size()-1,1);
                    while (durstr.size() > 0 && durstr.front() == ' ') durstr.erase(0,1);
                    while (durstr.size() > 0 && durstr.back() == ' ') durstr.erase(durstr.size()-1,1);
                    // konversi sederhana
                    int id = 0;
                    int dur = 0;
                    bool okParse = true;
                    // parse id
                    if (idstr.size() == 0) okParse = false;
                    else {
                        bool neg = false;
                        int idxs = 0;
                        if (idstr[0] == '-') { neg = true; idxs = 1; }
                        for (int k = idxs; k < (int)idstr.size(); ++k) {
                            if (idstr[k] < '0' || idstr[k] > '9') { okParse = false; break; }
                            id = id * 10 + (idstr[k] - '0');
                        }
                        if (neg) id = -id;
                    }
                    // parse dur
                    if (okParse) {
                        if (durstr.size() == 0) okParse = false;
                        else {
                            for (int k = 0; k < (int)durstr.size(); ++k) {
                                if (durstr[k] < '0' || durstr[k] > '9') { okParse = false; break; }
                                dur = dur * 10 + (durstr[k] - '0');
                            }
                        }
                    }
                    if (okParse) {
                        if (tambahLagu(LaguS(id, judul, dur))) ++ditambahkan;
                        else break; // penuh
                    }
                }
            }
            pos = semi + 1;
        }
        return ditambahkan;
    }

    // Stress test: tambah sejumlah lagu palsu (id mulai dari startId)
    int tambahFake(int startId, int n) {
        int added = 0;
        for (int i = 0; i < n && jumlah < KAPASITAS; ++i) {
            int id = startId + i;
            string jud = string("Fake_") + std::to_string(id);
            int dur = 60 + (i % 300);
            if (tambahLagu(LaguS(id, jud, dur))) ++added;
            else break;
        }
        return added;
    }

    // Copy to new PerpustakaanStatis (deep copy)
    PerpustakaanStatis* salin() const {
        PerpustakaanStatis* p = new PerpustakaanStatis();
        for (int i = 0; i < jumlah; ++i) p->tambahLagu(arr[i]);
        return p;
    }

    // Flatten: kembalikan array baru dari semua lagu (caller harus delete[])
    // Karena ini satu array statis (tidak ada anak tingkat lanjut), kita cukup kembalikan salinan
    LaguS* flattenKeArray(int& outN) const {
        if (jumlah == 0) { outN = 0; return 0; }
        LaguS* a = new LaguS[jumlah];
        for (int i = 0; i < jumlah; ++i) a[i] = arr[i];
        outN = jumlah;
        return a;
    }

    // Reverse bubble rotate (rotate kanan sebanyak k)
    void rotasiKanan(int k) {
        if (jumlah <= 1) return;
        k = k % jumlah;
        if (k < 0) k += jumlah;
        if (k == 0) return;
        // simple rotate by reversal algorithm
        // reverse all
        int i = 0, j = jumlah - 1;
        while (i < j) { LaguS tmp = arr[i]; arr[i] = arr[j]; arr[j] = tmp; ++i; --j; }
        // reverse first k
        i = 0; j = k - 1;
        while (i < j) { LaguS tmp = arr[i]; arr[i] = arr[j]; arr[j] = tmp; ++i; --j; }
        // reverse rest
        i = k; j = jumlah - 1;
        while (i < j) { LaguS tmp = arr[i]; arr[i] = arr[j]; arr[j] = tmp; ++i; --j; }
    }

    // Generator LCG sederhana (deterministik)
    unsigned int seed_lcg;
    void seedLCG(unsigned int s) { seed_lcg = s; }
    unsigned int lcgRand() {
        seed_lcg = (1664525u * seed_lcg + 1013904223u);
        return seed_lcg;
    }

    // Shuffle in-place (Fisher-Yates) menggunakan lcgRand
    void acakInPlace() {
        if (jumlah <= 1) return;
        for (int i = jumlah - 1; i > 0; --i) {
            unsigned int r = lcgRand();
            int j = (int)(r % (unsigned int)(i + 1));
            LaguS tmp = arr[i]; arr[i] = arr[j]; arr[j] = tmp;
        }
    }

    // Cari semua lagu yang mengandung kata kunci (case-sensitive simple)
    // Cetak langsung
    void cariDenganKataKunci(const string& kata) const {
        cout << "Hasil pencarian kata: \"" << kata << "\":" << endl;
        bool ada = false;
        for (int i = 0; i < jumlah; ++i) {
            if (arr[i].judul.find(kata) != string::npos) {
                cout << " [" << arr[i].id << "] " << arr[i].judul << " (" << arr[i].durasi_detik << "s)" << endl;
                ada = true;
            }
        }
        if (!ada) cout << " - Tidak ada hasil." << endl;
    }

    // Tukar dua index (safety check)
    bool tukarIndex(int i, int j) {
        if (i < 0 || j < 0 || i >= jumlah || j >= jumlah) return false;
        LaguS tmp = arr[i]; arr[i] = arr[j]; arr[j] = tmp;
        return true;
    }

    // Sisipkan lagu pada posisi index (shift right)
    bool sisipPadaIndex(int idx, const LaguS& l) {
        if (idx < 0 || idx > jumlah) return false;
        if (jumlah >= KAPASITAS) return false;
        for (int i = jumlah; i > idx; --i) arr[i] = arr[i - 1];
        arr[idx] = l;
        jumlah++;
        return true;
    }

    // Hapus lagu pada index tertentu
    bool hapusPadaIndex(int idx) {
        if (idx < 0 || idx >= jumlah) return false;
        for (int i = idx; i < jumlah - 1; ++i) arr[i] = arr[i + 1];
        jumlah--;
        return true;
    }

    // Hitung total durasi semua lagu dalam perpustakaan
    int totalDurasi() const {
        int sum = 0;
        for (int i = 0; i < jumlah; ++i) sum += arr[i].durasi_detik;
        return sum;
    }

    // Print ringkasan durasi (menit:detik)
    void printRingkasanDurasi() const {
        int total = totalDurasi();
        int m = total / 60;
        int s = total % 60;
        cout << "Total durasi = " << total << " detik (" << m << "m " << s << "s)" << endl;
    }
};


void demo_week02_basic() {
    cout << "\n-- DEMO MINGGU 2: Dasar Perpustakaan Statis --\n";
    PerpustakaanStatis p;
    p.tambahLagu(LaguS(1, "Nada Senja", 210));
    p.tambahLagu(LaguS(2, "Mentari Pagi", 180));
    p.tambahLagu(LaguS(3, "Hujan Malam", 240));
    p.tampilkanSemua();
    p.printRingkasanDurasi();
}

void demo_week02_cari_urut() {
    cout << "\n-- DEMO: Pencarian & Pengurutan --\n";
    PerpustakaanStatis p;
    p.bulkTambahDariCSVString("10,Alpha,120;11,Zeta,200;12,Beta,150;13,Omega,90;");
    p.tampilkanSemua();
    cout << "Urut berdasarkan judul:\n";
    p.urutkanBerdasarJudul();
    p.tampilkanSemua();
    cout << "Urut berdasarkan durasi:\n";
    p.urutkanBerdasarDurasi();
    p.tampilkanSemua();
    cout << "Cari kata 'Zeta':\n";
    p.cariDenganKataKunci("Zeta");
}

void demo_week02_bulk_stress() {
    cout << "\n-- DEMO: Bulk tambah & Stress test --\n";
    PerpustakaanStatis p;
    int added = p.bulkTambahDariCSVString("100,Long1,400;101,Short1,50;102,Mid1,220;103,Long2,360;");
    cout << "Ditambahkan dari CSV: " << added << endl;
    int added2 = p.tambahFake(2000, 180);
    cout << "Tambahkan fake: " << added2 << " entri (maks kapasitas " << PerpustakaanStatis::KAPASITAS << ")\n";
    p.tampilkanSemua();
    p.printRingkasanDurasi();
}

void demo_week02_flatten_shuffle() {
    cout << "\n-- DEMO: Flatten & Acak --\n";
    PerpustakaanStatis p;
    p.bulkTambahDariCSVString("1,A,100;2,B,110;3,C,120;4,D,130;5,E,140;");
    p.seedLCG(42424242u);
    p.acakInPlace();
    p.tampilkanSemua();
    int n = 0;
    LaguS* arr = p.flattenKeArray(n);
    if (arr != 0) {
        cout << "Flattened array jumlah = " << n << endl;
        for (int i = 0; i < n; ++i) cout << " - " << arr[i].id << " " << arr[i].judul << "\n";
        delete[] arr;
    }
}

void demo_week02_manipulasi_index() {
    cout << "\n-- DEMO: Manipulasi Index --\n";
    PerpustakaanStatis p;
    p.tambahLagu(LaguS(1, "Satu", 100));
    p.tambahLagu(LaguS(2, "Dua", 110));
    p.tambahLagu(LaguS(3, "Tiga", 120));
    p.tampilkanSemua();
    cout << "Sisipkan pada index 1:\n";
    p.sisipPadaIndex(1, LaguS(99, "Masuk", 45));
    p.tampilkanSemua();
    cout << "Hapus index 2:\n";
    p.hapusPadaIndex(2);
    p.tampilkanSemua();
}

void demo_week02_rotate_reverse() {
    cout << "\n-- DEMO: Rotasi & Reverse --\n";
    PerpustakaanStatis p;
    p.bulkTambahDariCSVString("1,A,100;2,B,110;3,C,120;4,D,130;5,E,140;");
    p.tampilkanSemua();
    cout << "Rotasi kanan 2:\n";
    p.rotasiKanan(2);
    p.tampilkanSemua();
    cout << "Balik urutan:\n";
    p.balikUrutan();
    p.tampilkanSemua();
}

void demo_week02_search_filter_examples() {
    cout << "\n-- DEMO: Pencarian kata & filter durasi --\n";
    PerpustakaanStatis p;
    p.bulkTambahDariCSVString("1,Hello,200;2,World,150;3,HelloWorld,300;4,Sun,90;");
    p.cariDenganKataKunci("Hello");
    p.tampilkanDurasiLebihDari(160);
}

void demo_week02_all() {
    cout << "=== DEMO MINGGU 2 ===\n";
    demo_week02_basic();
    demo_week02_cari_urut();
    demo_week02_bulk_stress();
    demo_week02_flatten_shuffle();
    demo_week02_manipulasi_index();
    demo_week02_rotate_reverse();
    demo_week02_search_filter_examples();
    cout << "=== SELESAI DEMO MINGGU 2 ===\n";
}
