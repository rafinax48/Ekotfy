#include <iostream>
#include <string>

using std::string;
using std::cout;
using std::endl;

struct Lagu {
    int id;
    string judul;
    int durasi_detik;

    Lagu() : id(0), judul(""), durasi_detik(0) {}
    Lagu(int i, const string& j, int d) : id(i), judul(j), durasi_detik(d) {}
};

class DaftarPutar {
public:
    string nama;

    Lagu laguArr[20];
    int jumlahLagu;

    DaftarPutar* anak[10];
    int jumlahAnak;

    Lagu laguTerhapusTerakhir;
    bool adaLaguTerhapus;
    DaftarPutar* dariManaTerhapus;

    DaftarPutar(const string& n)
        : nama(n), jumlahLagu(0), jumlahAnak(0), adaLaguTerhapus(false), dariManaTerhapus(0) {
        for (int i = 0; i < 10; ++i) anak[i] = 0;
    }

    ~DaftarPutar() {
        for (int i = 0; i < jumlahAnak; ++i) {
            if (anak[i] != 0) {
                delete anak[i];
                anak[i] = 0;
            }
        }
    }

    bool tambahLagu(const Lagu& lg) {
        if (jumlahLagu >= 20) return false;
        laguArr[jumlahLagu++] = lg;
        return true;
    }

    bool tambahAnak(DaftarPutar* p) {
        if (jumlahAnak >= 10) return false;
        anak[jumlahAnak++] = p;
        return true;
    }

    bool hapusLaguMenurutIndex(int idx) {
        if (idx < 0 || idx >= jumlahLagu) return false;
        laguTerhapusTerakhir = laguArr[idx];
        adaLaguTerhapus = true;
        dariManaTerhapus = this;
        for (int j = idx; j < jumlahLagu - 1; ++j) laguArr[j] = laguArr[j + 1];
        jumlahLagu--;
        return true;
    }

    bool batalkanHapusTerakhir() {
        if (!adaLaguTerhapus) return false;
        if (jumlahLagu >= 20) return false;
        laguArr[jumlahLagu++] = laguTerhapusTerakhir;
        adaLaguTerhapus = false;
        dariManaTerhapus = 0;
        return true;
    }
};

string formatDurasi(int detik) {
    int m = detik / 60;
    int s = detik % 60;
    return std::to_string(m) + "m " + std::to_string(s) + "s";
}

void cetakDaftarRekursif(DaftarPutar* p, int level = 0) {
    if (p == 0) return;
    for (int i = 0; i < level * 2; ++i) cout << ' ';
    cout << "Daftar: " << p->nama << '\n';
    for (int i = 0; i < p->jumlahLagu; ++i) {
        for (int j = 0; j < level * 2; ++j) cout << ' ';
        cout << "  - [" << p->laguArr[i].id << "] " << p->laguArr[i].judul
             << " (" << formatDurasi(p->laguArr[i].durasi_detik) << ")\n";
    }
    for (int k = 0; k < p->jumlahAnak; ++k) cetakDaftarRekursif(p->anak[k], level + 1);
}

int totalDurasiRekursif(DaftarPutar* p) {
    if (p == 0) return 0;
    int jumlah = 0;
    for (int i = 0; i < p->jumlahLagu; ++i) jumlah += p->laguArr[i].durasi_detik;
    for (int k = 0; k < p->jumlahAnak; ++k) jumlah += totalDurasiRekursif(p->anak[k]);
    return jumlah;
}

int hitungDaftarRekursif(DaftarPutar* p) {
    if (p == 0) return 0;
    int cnt = 1;
    for (int i = 0; i < p->jumlahAnak; ++i) cnt += hitungDaftarRekursif(p->anak[i]);
    return cnt;
}

int kedalamanDaftarRekursif(DaftarPutar* p) {
    if (p == 0) return 0;
    int mx = 0;
    for (int i = 0; i < p->jumlahAnak; ++i) {
        int d = kedalamanDaftarRekursif(p->anak[i]);
        if (d > mx) mx = d;
    }
    return 1 + mx;
}

int hitungJumlahLaguRekursif(DaftarPutar* p) {
    if (p == 0) return 0;
    int cnt = p->jumlahLagu;
    for (int i = 0; i < p->jumlahAnak; ++i) cnt += hitungJumlahLaguRekursif(p->anak[i]);
    return cnt;
}

Lagu* cariLaguByIdRekursif(DaftarPutar* p, int id) {
    if (p == 0) return 0;
    for (int i = 0; i < p->jumlahLagu; ++i) if (p->laguArr[i].id == id) return &p->laguArr[i];
    for (int i = 0; i < p->jumlahAnak; ++i) {
        Lagu* r = cariLaguByIdRekursif(p->anak[i], id);
        if (r != 0) return r;
    }
    return 0;
}

Lagu* cariLaguByJudulRekursif(DaftarPutar* p, const string& judul) {
    if (p == 0) return 0;
    for (int i = 0; i < p->jumlahLagu; ++i) if (p->laguArr[i].judul == judul) return &p->laguArr[i];
    for (int i = 0; i < p->jumlahAnak; ++i) {
        Lagu* r = cariLaguByJudulRekursif(p->anak[i], judul);
        if (r != 0) return r;
    }
    return 0;
}

bool hapusLaguByIdRekursif(DaftarPutar* p, int id) {
    if (p == 0) return false;
    for (int i = 0; i < p->jumlahLagu; ++i) {
        if (p->laguArr[i].id == id) {
            p->laguTerhapusTerakhir = p->laguArr[i];
            p->adaLaguTerhapus = true;
            p->dariManaTerhapus = p;
            for (int j = i; j < p->jumlahLagu - 1; ++j) p->laguArr[j] = p->laguArr[j + 1];
            p->jumlahLagu--;
            return true;
        }
    }
    for (int k = 0; k < p->jumlahAnak; ++k) if (hapusLaguByIdRekursif(p->anak[k], id)) return true;
    return false;
}

bool batalkanHapusDiNode(DaftarPutar* p) {
    if (p == 0) return false;
    if (!p->adaLaguTerhapus) return false;
    if (p->jumlahLagu >= 20) return false;
    p->laguArr[p->jumlahLagu++] = p->laguTerhapusTerakhir;
    p->adaLaguTerhapus = false;
    p->dariManaTerhapus = 0;
    return true;
}

void isiArrayRekursif(DaftarPutar* node, Lagu* arr, int& idx) {
    if (node == 0) return;
    for (int i = 0; i < node->jumlahLagu; ++i) arr[idx++] = node->laguArr[i];
    for (int k = 0; k < node->jumlahAnak; ++k) isiArrayRekursif(node->anak[k], arr, idx);
}

Lagu* flattenKeArray(DaftarPutar* p, int& keluarJumlah) {
    keluarJumlah = hitungJumlahLaguRekursif(p);
    if (keluarJumlah == 0) return 0;
    Lagu* arr = new Lagu[keluarJumlah];
    int idx = 0;
    isiArrayRekursif(p, arr, idx);
    return arr;
}

DaftarPutar* salinDaftarPutar(DaftarPutar* p) {
    if (p == 0) return 0;
    DaftarPutar* salin = new DaftarPutar(p->nama + " (salinan)");
    for (int i = 0; i < p->jumlahLagu; ++i) salin->tambahLagu(p->laguArr[i]);
    for (int k = 0; k < p->jumlahAnak; ++k) {
        DaftarPutar* a = salinDaftarPutar(p->anak[k]);
        if (a != 0) salin->tambahAnak(a);
    }
    return salin;
}

void urutkanLaguBerdasarJudul(DaftarPutar* p) {
    if (p == 0) return;
    for (int i = 0; i < p->jumlahLagu - 1; ++i) {
        for (int j = 0; j < p->jumlahLagu - 1 - i; ++j) {
            if (p->laguArr[j].judul > p->laguArr[j + 1].judul) {
                Lagu tmp = p->laguArr[j];
                p->laguArr[j] = p->laguArr[j + 1];
                p->laguArr[j + 1] = tmp;
            }
        }
    }
}

void urutkanLaguBerdasarDurasi(DaftarPutar* p) {
    if (p == 0) return;
    for (int i = 0; i < p->jumlahLagu - 1; ++i) {
        for (int j = 0; j < p->jumlahLagu - 1 - i; ++j) {
            if (p->laguArr[j].durasi_detik > p->laguArr[j + 1].durasi_detik) {
                Lagu tmp = p->laguArr[j];
                p->laguArr[j] = p->laguArr[j + 1];
                p->laguArr[j + 1] = tmp;
            }
        }
    }
}

void daftarLebihDariRekursif(DaftarPutar* p, int ambangDetik) {
    if (p == 0) return;
    cout << "Daftar: " << p->nama << '\n';
    for (int i = 0; i < p->jumlahLagu; ++i) {
        if (p->laguArr[i].durasi_detik >= ambangDetik) {
            cout << " - [" << p->laguArr[i].id << "] " << p->laguArr[i].judul
                 << " (" << formatDurasi(p->laguArr[i].durasi_detik) << ")\n";
        }
    }
    for (int k = 0; k < p->jumlahAnak; ++k) daftarLebihDariRekursif(p->anak[k], ambangDetik);
}

DaftarPutar* gabungDuaDaftar(DaftarPutar* a, DaftarPutar* b, const string& namaBaru) {
    DaftarPutar* res = new DaftarPutar(namaBaru);
    if (a != 0) for (int i = 0; i < a->jumlahLagu; ++i) res->tambahLagu(a->laguArr[i]);
    if (b != 0) for (int i = 0; i < b->jumlahLagu; ++i) res->tambahLagu(b->laguArr[i]);
    return res;
}

bool pindahLaguById(DaftarPutar* sumber, int id, DaftarPutar* tujuan) {
    if (sumber == 0 || tujuan == 0) return false;
    bool terhapus = hapusLaguByIdRekursif(sumber, id);
    if (!terhapus) return false;

    DaftarPutar* pemilik = 0;
    extern DaftarPutar* cariPemilikTerhapus(DaftarPutar*);

    pemilik = cariPemilikTerhapus(sumber);
    if (pemilik == 0) return false;
    if (!tujuan->tambahLagu(pemilik->laguTerhapusTerakhir)) {
        pemilik->batalkanHapusTerakhir();
        return false;
    }
    pemilik->adaLaguTerhapus = false;
    pemilik->dariManaTerhapus = 0;
    return true;
}

DaftarPutar* cariPemilikTerhapus(DaftarPutar* p) {
    if (p == 0) return 0;
    if (p->adaLaguTerhapus) return p;
    for (int i = 0; i < p->jumlahAnak; ++i) {
        DaftarPutar* r = cariPemilikTerhapus(p->anak[i]);
        if (r != 0) return r;
    }
    return 0;
}

unsigned int benih_lcg = 987654321u;
unsigned int acak_lcg() {
    benih_lcg = (1664525u * benih_lcg + 1013904223u);
    return benih_lcg;
}

void acakArrayLagu(Lagu* arr, int n) {
    if (arr == 0 || n <= 1) return;
    for (int i = n - 1; i > 0; --i) {
        unsigned int r = acak_lcg();
        int j = (int)(r % (unsigned int)(i + 1));
        Lagu tmp = arr[i];
        arr[i] = arr[j];
        arr[j] = tmp;
    }
}


DaftarPutar* buatContohDaftar() {
    DaftarPutar* root = new DaftarPutar("Daftar Utama");
    root->tambahLagu(Lagu(1, "Lagu A", 210));
    root->tambahLagu(Lagu(2, "Lagu B", 180));

    DaftarPutar* santai = new DaftarPutar("Santai");
    santai->tambahLagu(Lagu(3, "Lagu C", 240));
    santai->tambahLagu(Lagu(6, "Lagu F", 150));

    DaftarPutar* olahraga = new DaftarPutar("Olahraga");
    olahraga->tambahLagu(Lagu(4, "Lagu D", 200));
    olahraga->tambahLagu(Lagu(5, "Lagu E", 190));

    santai->tambahAnak(olahraga);
    root->tambahAnak(santai);

    return root;
}

DaftarPutar* buatDaftarLain() {
    DaftarPutar* p = new DaftarPutar("Daftar Lain");
    p->tambahLagu(Lagu(10, "Alpha", 120));
    p->tambahLagu(Lagu(11, "Beta", 150));
    p->tambahLagu(Lagu(12, "Gamma", 180));
    return p;
}


void demo_cetak_dan_total() {
    cout << "\n-- demo: cetak & total durasi --\n";
    DaftarPutar* root = buatContohDaftar();
    cetakDaftarRekursif(root);
    cout << "Total durasi: " << totalDurasiRekursif(root) << " detik (" << formatDurasi(totalDurasiRekursif(root)) << ")\n";
    delete root;
}

void demo_hitung_dan_kedalaman() {
    cout << "\n-- demo: hitung & kedalaman --\n";
    DaftarPutar* root = buatContohDaftar();
    cout << "Jumlah daftar: " << hitungDaftarRekursif(root) << "\n";
    cout << "Kedalaman: " << kedalamanDaftarRekursif(root) << "\n";
    cout << "Jumlah lagu total: " << hitungJumlahLaguRekursif(root) << "\n";
    delete root;
}

void demo_cari_hapus_undo() {
    cout << "\n-- demo: cari, hapus, undo --\n";
    DaftarPutar* root = buatContohDaftar();
    Lagu* lg = cariLaguByIdRekursif(root, 4);
    if (lg != 0) cout << "Ditemukan: " << lg->judul << "\n";
    else cout << "Tidak ditemukan\n";

    bool oke = hapusLaguByIdRekursif(root, 2);
    cout << "Hapus id=2 -> " << (oke ? "berhasil" : "gagal") << "\n";
    cetakDaftarRekursif(root);

    // coba undo jika ada
    DaftarPutar* pem = cariPemilikTerhapus(root);
    if (pem != 0) {
        pem->batalkanHapusTerakhir();
        cout << "Undo dilakukan pada node: " << pem->nama << "\n";
    }
    cout << "Setelah undo (jika ada):\n";
    cetakDaftarRekursif(root);
    delete root;
}

void demo_flatten_clone_acak() {
    cout << "\n-- demo: flatten, salin, acak --\n";
    DaftarPutar* root = buatContohDaftar();
    int n = 0;
    Lagu* arr = flattenKeArray(root, n);
    cout << "Jumlah lagu hasil flatten: " << n << "\n";
    if (arr != 0) {
        acakArrayLagu(arr, n);
        cout << "Setelah acak (tampilkan 1..n):\n";
        for (int i = 0; i < n; ++i) cout << " - " << arr[i].id << " " << arr[i].judul << "\n";
        delete[] arr;
    }
    DaftarPutar* salinan = salinDaftarPutar(root);
    urutkanLaguBerdasarJudul(salinan);
    cout << "Salinan setelah diurutkan:\n";
    cetakDaftarRekursif(salinan);
    delete salinan;
    delete root;
}

void demo_gabung_pindah() {
    cout << "\n-- demo: gabung & pindah --\n";
    DaftarPutar* a = buatContohDaftar();
    DaftarPutar* b = buatDaftarLain();
    DaftarPutar* gab = gabungDuaDaftar(a, b, "Gabungan");
    cout << "Gabungan:\n";
    cetakDaftarRekursif(gab);

    bool pindah = pindahLaguById(a, 4, b);
    cout << "Pindah id=4 dari A ke B -> " << (pindah ? "berhasil" : "gagal") << "\n";

    delete gab;
    delete a;
    delete b;
}

void demo_daftar_panjang() {
    cout << "\n-- demo: daftar lagu lebih panjang --\n";
    DaftarPutar* p = buatContohDaftar();
    daftarLebihDariRekursif(p, 190);
    delete p;
}

void demo_matematika() {
    cout << "\n-- demo: contoh rekursi matematika --\n";
    extern long long faktorialRekursif(int);
    cout << "5! = " << faktorialRekursif(5) << "\n";
}

long long faktorialRekursif(int n) {
    if (n <= 1) return 1;
    return n * faktorialRekursif(n - 1);
}

void demo_week01() {
    cout << "=== DEMO MINGGU 1 ===\n";
    demo_cetak_dan_total();
    demo_hitung_dan_kedalaman();
    demo_cari_hapus_undo();
    demo_flatten_clone_acak();
    demo_gabung_pindah();
    demo_daftar_panjang();
    demo_matematika();
    cout << "=== SELESAI DEMO MINGGU 1 ===\n";
}