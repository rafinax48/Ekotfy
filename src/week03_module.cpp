#include <iostream>
#include <string>

using std::string;
using std::cout;
using std::endl;

struct LaguDyn {
    int id;
    string judul;
    int durasi_detik;

    LaguDyn() : id(0), judul(""), durasi_detik(0) {}
    LaguDyn(int i, const string& j, int d) : id(i), judul(j), durasi_detik(d) {}
};

class ArrayDinamisLagu {
public:
    LaguDyn* data; 
    int ukuran; 
    int kapasitas;

    ArrayDinamisLagu(int kapasitas_awal = 4) {
        if (kapasitas_awal < 1) kapasitas_awal = 4;
        data = new LaguDyn[kapasitas_awal];
        ukuran = 0;
        kapasitas = kapasitas_awal;
    }

    ArrayDinamisLagu(const ArrayDinamisLagu& lain) {
        kapasitas = lain.kapasitas;
        ukuran = lain.ukuran;
        data = new LaguDyn[kapasitas];
        for (int i = 0; i < ukuran; ++i) data[i] = lain.data[i];
    }

    ArrayDinamisLagu& operator=(const ArrayDinamisLagu& lain) {
        if (this == &lain) return *this;
        delete[] data;
        kapasitas = lain.kapasitas;
        ukuran = lain.ukuran;
        data = new LaguDyn[kapasitas];
        for (int i = 0; i < ukuran; ++i) data[i] = lain.data[i];
        return *this;
    }

    ~ArrayDinamisLagu() {
        delete[] data;
        data = 0;
        ukuran = 0;
        kapasitas = 0;
    }

    bool kosong() const { return ukuran == 0; }

    bool ensureCapacity(int target) {
        if (kapasitas >= target) return true;
        int baru = kapasitas;
        while (baru < target) baru *= 2;
        LaguDyn* tmp = new LaguDyn[baru];
        for (int i = 0; i < ukuran; ++i) tmp[i] = data[i];
        delete[] data;
        data = tmp;
        kapasitas = baru;
        return true;
    }

    bool tambah(const LaguDyn& l) {
        if (ukuran + 1 > kapasitas) ensureCapacity(ukuran + 1);
        data[ukuran++] = l;
        return true;
    }

    bool sisip(int index, const LaguDyn& l) {
        if (index < 0 || index > ukuran) return false;
        if (ukuran + 1 > kapasitas) ensureCapacity(ukuran + 1);
        for (int i = ukuran; i > index; --i) data[i] = data[i - 1];
        data[index] = l;
        ++ukuran;
        return true;
    }

    bool hapusIndex(int index) {
        if (index < 0 || index >= ukuran) return false;
        for (int i = index; i < ukuran - 1; ++i) data[i] = data[i + 1];
        --ukuran;
        return true;
    }

    int cariIndexById(int id) const {
        for (int i = 0; i < ukuran; ++i) if (data[i].id == id) return i;
        return -1;
    }

    int cariIndexByJudul(const string& judul) const {
        for (int i = 0; i < ukuran; ++i) if (data[i].judul == judul) return i;
        return -1;
    }

    bool hapusById(int id) {
        int idx = cariIndexById(id);
        if (idx < 0) return false;
        return hapusIndex(idx);
    }

    LaguDyn* ambilPointer(int index) {
        if (index < 0 || index >= ukuran) return 0;
        return &data[index];
    }

    void shrinkToFit() {
        if (kapasitas == ukuran) return;
        if (ukuran == 0) {
            delete[] data;
            kapasitas = 1;
            data = new LaguDyn[kapasitas];
            return;
        }
        LaguDyn* tmp = new LaguDyn[ukuran];
        for (int i = 0; i < ukuran; ++i) tmp[i] = data[i];
        delete[] data;
        data = tmp;
        kapasitas = ukuran;
    }

    void clear() {
        ukuran = 0;
    }

    bool tukarIndex(int a, int b) {
        if (a < 0 || b < 0 || a >= ukuran || b >= ukuran) return false;
        LaguDyn tmp = data[a]; data[a] = data[b]; data[b] = tmp;
        return true;
    }

    void balikUrutan() {
        int i = 0, j = ukuran - 1;
        while (i < j) { tukarIndex(i, j); ++i; --j; }
    }

    void urutkanBerdasarJudul() {
        for (int i = 0; i < ukuran - 1; ++i) {
            for (int j = 0; j < ukuran - 1 - i; ++j) {
                if (data[j].judul > data[j + 1].judul) {
                    LaguDyn tmp = data[j]; data[j] = data[j + 1]; data[j + 1] = tmp;
                }
            }
        }
    }

    void urutkanBerdasarDurasi() {
        for (int i = 0; i < ukuran - 1; ++i) {
            for (int j = 0; j < ukuran - 1 - i; ++j) {
                if (data[j].durasi_detik > data[j + 1].durasi_detik) {
                    LaguDyn tmp = data[j]; data[j] = data[j + 1]; data[j + 1] = tmp;
                }
            }
        }
    }

    LaguDyn* flattenToArray(int& outN) const {
        if (ukuran == 0) { outN = 0; return 0; }
        LaguDyn* arr = new LaguDyn[ukuran];
        for (int i = 0; i < ukuran; ++i) arr[i] = data[i];
        outN = ukuran;
        return arr;
    }

    ArrayDinamisLagu gabung(const ArrayDinamisLagu& lain) const {
        ArrayDinamisLagu hasil(ukuran + lain.ukuran);
        for (int i = 0; i < ukuran; ++i) hasil.tambah(data[i]);
        for (int i = 0; i < lain.ukuran; ++i) hasil.tambah(lain.data[i]);
        return hasil;
    }

    ArrayDinamisLagu filterDurasi(int threshold) const {
        ArrayDinamisLagu hasil;
        for (int i = 0; i < ukuran; ++i) {
            if (data[i].durasi_detik >= threshold) hasil.tambah(data[i]);
        }
        return hasil;
    }

    void tampilkanSemua() const {
        cout << "ArrayDinamisLagu: jumlah=" << ukuran << " kapasitas=" << kapasitas << "\n";
        for (int i = 0; i < ukuran; ++i) {
            cout << " [" << data[i].id << "] " << data[i].judul << " (" << data[i].durasi_detik << "s)\n";
        }
    }

    int totalDurasi() const {
        int sum = 0;
        for (int i = 0; i < ukuran; ++i) sum += data[i].durasi_detik;
        return sum;
    }
};

void demo_week03_tambah_sisip() {
    cout << "\n-- DEMO WEEK 3: tambah & sisip --\n";
    ArrayDinamisLagu arr;
    arr.tambah(LaguDyn(1, "Nada Senja", 210));
    arr.tambah(LaguDyn(2, "Mentari Pagi", 180));
    arr.tambah(LaguDyn(3, "Hujan Malam", 240));
    arr.tampilkanSemua();

    cout << "Sisip pada index 1:\n";
    arr.sisip(1, LaguDyn(99, "Masuk", 45));
    arr.tampilkanSemua();

    cout << "Hapus index 2:\n";
    arr.hapusIndex(2);
    arr.tampilkanSemua();
}

void demo_week03_resize_clone() {
    cout << "\n-- DEMO WEEK 3: resize & clone --\n";
    ArrayDinamisLagu a(2);
    a.tambah(LaguDyn(10, "A", 100));
    a.tambah(LaguDyn(11, "B", 110));
    a.tambah(LaguDyn(12, "C", 120));
    a.tampilkanSemua();
    cout << "Total durasi: " << a.totalDurasi() << "s\n";

    ArrayDinamisLagu b = a;
    cout << "Salinan b:\n";
    b.tampilkanSemua();

    a.shrinkToFit();
    cout << "Setelah shrinkToFit untuk a:\n";
    a.tampilkanSemua();
}

void demo_week03_sort_filter() {
    cout << "\n-- DEMO WEEK 3: sort & filter --\n";
    ArrayDinamisLagu a;
    a.tambah(LaguDyn(21, "Zeta", 200));
    a.tambah(LaguDyn(22, "Alpha", 120));
    a.tambah(LaguDyn(23, "Beta", 150));
    a.tampilkanSemua();

    cout << "Urut berdasarkan judul:\n";
    a.urutkanBerdasarJudul();
    a.tampilkanSemua();

    cout << "Filter durasi >= 150:\n";
    ArrayDinamisLagu f = a.filterDurasi(150);
    f.tampilkanSemua();
}

void demo_week03_flatten_shuffle() {
    cout << "\n-- DEMO WEEK 3: flatten & shuffle (LCG) --\n";
    ArrayDinamisLagu a;
    for (int i = 1; i <= 8; ++i) a.tambah(LaguDyn(100 + i, string("L") + std::to_string(i), 90 + i * 10));
    a.tampilkanSemua();
    int n = 0;
    LaguDyn* arr = a.flattenToArray(n);
    if (arr != 0) {
        // shuffle simple LCG inside demo (local)
        unsigned int seed = 424242u;
        for (int i = n - 1; i > 0; --i) {
            seed = (1664525u * seed + 1013904223u);
            int j = (int)(seed % (unsigned int)(i + 1));
            LaguDyn tmp = arr[i]; arr[i] = arr[j]; arr[j] = tmp;
        }
        cout << "Setelah shuffle (tampilkan):\n";
        for (int i = 0; i < n; ++i) cout << " - " << arr[i].id << " " << arr[i].judul << "\n";
        delete[] arr;
    }
}

void demo_week03_all() {
    cout << "=== DEMO MINGGU 3 ===\n";
    demo_week03_tambah_sisip();
    demo_week03_resize_clone();
    demo_week03_sort_filter();
    demo_week03_flatten_shuffle();
    cout << "=== SELESAI DEMO MINGGU 3 ===\n";
}
