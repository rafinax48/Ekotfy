#include <iostream>
#include <string>

using std::string;
using std::cout;
using std::endl;

struct LaguNode {
    int id;
    string judul;
    int durasi_detik;

    LaguNode() : id(0), judul(""), durasi_detik(0) {}
    LaguNode(int i, const string& j, int d) : id(i), judul(j), durasi_detik(d) {}
};

struct Node {
    LaguNode data;
    Node* next;
    Node(const LaguNode& lg) : data(lg), next(0) {}
};

class DaftarBerantai {
private:
    Node* kepala;
    Node* ekor;

    void cetakRekursifNode(Node* n, int idx) const {
        if (n == 0) return;
        cout << " [" << idx << "] (" << n->data.id << ") " << n->data.judul
             << " - " << n->data.durasi_detik << "s\n";
        cetakRekursifNode(n->next, idx + 1);
    }

    int hitungRekursifNode(Node* n) const {
        if (n == 0) return 0;
        return 1 + hitungRekursifNode(n->next);
    }

    Node* reverseRekursifNode(Node* curr, Node* prev) {
        if (curr == 0) return prev;
        Node* next = curr->next;
        curr->next = prev;
        return reverseRekursifNode(next, curr);
    }

    Node* findMid(Node* start) {
        if (start == 0) return 0;
        Node* slow = start;
        Node* fast = start->next;
        while (fast != 0 && fast->next != 0) {
            slow = slow->next;
            fast = fast->next->next;
        }
        return slow;
    }

    Node* mergeSorted(Node* a, Node* b) {
        if (a == 0) return b;
        if (b == 0) return a;
        Node* head = 0;
        if (a->data.id <= b->data.id) {
            head = a;
            head->next = mergeSorted(a->next, b);
        } else {
            head = b;
            head->next = mergeSorted(a, b->next);
        }
        return head;
    }

    Node* mergeSortNode(Node* start) {
        if (start == 0 || start->next == 0) return start;
        Node* mid = findMid(start);
        Node* second = mid->next;
        mid->next = 0;
        Node* left = mergeSortNode(start);
        Node* right = mergeSortNode(second);
        return mergeSorted(left, right);
    }

public:
    DaftarBerantai() : kepala(0), ekor(0) {}

    ~DaftarBerantai() {
        Node* cur = kepala;
        while (cur != 0) {
            Node* nxt = cur->next;
            delete cur;
            cur = nxt;
        }
        kepala = ekor = 0;
    }

    void tambahAkhir(const LaguNode& lg) {
        Node* n = new Node(lg);
        if (kepala == 0) {
            kepala = ekor = n;
        } else {
            ekor->next = n;
            ekor = n;
        }
    }

    void tambahAwal(const LaguNode& lg) {
        Node* n = new Node(lg);
        n->next = kepala;
        kepala = n;
        if (ekor == 0) ekor = n;
    }

    bool tambahSetelahId(int idCari, const LaguNode& lg) {
        Node* p = kepala;
        while (p != 0) {
            if (p->data.id == idCari) {
                Node* n = new Node(lg);
                n->next = p->next;
                p->next = n;
                if (p == ekor) ekor = n;
                return true;
            }
            p = p->next;
        }
        return false;
    }

    bool hapusById(int idCari) {
        if (kepala == 0) return false;
        if (kepala->data.id == idCari) {
            Node* tmp = kepala;
            kepala = kepala->next;
            if (kepala == 0) ekor = 0;
            delete tmp;
            return true;
        }
        Node* prev = kepala;
        Node* cur = kepala->next;
        while (cur != 0) {
            if (cur->data.id == idCari) {
                prev->next = cur->next;
                if (cur == ekor) ekor = prev;
                delete cur;
                return true;
            }
            prev = cur;
            cur = cur->next;
        }
        return false;
    }

    Node* cariById(int idCari) const {
        Node* p = kepala;
        while (p != 0) {
            if (p->data.id == idCari) return p;
            p = p->next;
        }
        return 0;
    }

    int hitung() const {
        int c = 0;
        Node* p = kepala;
        while (p != 0) { ++c; p = p->next; }
        return c;
    }

    int hitungRekursif() const { return hitungRekursifNode(kepala); }

    void cetak() const {
        cout << "Daftar Berantai (iteratif):\n";
        Node* p = kepala;
        int idx = 0;
        while (p != 0) {
            cout << " [" << idx << "] (" << p->data.id << ") " << p->data.judul
                 << " - " << p->data.durasi_detik << "s\n";
            p = p->next;
            ++idx;
        }
    }

    void cetakRekursif() const {
        cout << "Daftar Berantai (rekursif):\n";
        cetakRekursifNode(kepala, 0);
    }

    void balikIteratif() {
        Node* prev = 0;
        Node* cur = kepala;
        ekor = kepala;
        while (cur != 0) {
            Node* nxt = cur->next;
            cur->next = prev;
            prev = cur;
            cur = nxt;
        }
        kepala = prev;
    }

    void balikRekursif() {
        ekor = kepala;
        kepala = reverseRekursifNode(kepala, 0);
    }

    bool detectCycle() const {
        Node* slow = kepala;
        Node* fast = kepala;
        while (fast != 0 && fast->next != 0) {
            slow = slow->next;
            fast = fast->next->next;
            if (slow == fast) return true;
        }
        return false;
    }

    void removeDuplicates() {
        Node* p = kepala;
        while (p != 0) {
            Node* runner = p;
            while (runner->next != 0) {
                if (runner->next->data.id == p->data.id) {
                    Node* dup = runner->next;
                    runner->next = dup->next;
                    if (dup == ekor) ekor = runner;
                    delete dup;
                } else {
                    runner = runner->next;
                }
            }
            p = p->next;
        }
    }

    LaguNode* toArray(int& outSize) const {
        outSize = hitung();
        if (outSize == 0) return 0;
        LaguNode* a = new LaguNode[outSize];
        Node* p = kepala;
        int idx = 0;
        while (p != 0) {
            a[idx++] = p->data;
            p = p->next;
        }
        return a;
    }

    void sortById() {
        kepala = mergeSortNode(kepala);
        Node* p = kepala;
        if (p == 0) { ekor = 0; return; }
        while (p->next != 0) p = p->next;
        ekor = p;
    }

    void concatMove(DaftarBerantai& lain) {
        if (lain.kepala == 0) return;
        if (kepala == 0) {
            kepala = lain.kepala;
            ekor = lain.ekor;
        } else {
            ekor->next = lain.kepala;
            ekor = lain.ekor;
        }
        lain.kepala = lain.ekor = 0;
    }

    int countLongerThan(int threshold) const {
        int cnt = 0;
        Node* p = kepala;
        while (p != 0) {
            if (p->data.durasi_detik >= threshold) ++cnt;
            p = p->next;
        }
        return cnt;
    }

    int indexOfId(int idCari) const {
        int idx = 0;
        Node* p = kepala;
        while (p != 0) {
            if (p->data.id == idCari) return idx;
            p = p->next;
            ++idx;
        }
        return -1;
    }

    bool swapByIndex(int a, int b) {
        if (a < 0 || b < 0) return false;
        if (a == b) return true;
        int size = hitung();
        if (a >= size || b >= size) return false;
        Node* p = kepala;
        Node* na = 0;
        Node* nb = 0;
        int idx = 0;
        while (p != 0) {
            if (idx == a) na = p;
            if (idx == b) nb = p;
            p = p->next;
            ++idx;
        }
        if (na != 0 && nb != 0) {
            LaguNode tmp = na->data;
            na->data = nb->data;
            nb->data = tmp;
            return true;
        }
        return false;
    }

    void ringkasan() const {
        int n = hitung();
        int sum = 0;
        Node* p = kepala;
        while (p != 0) { sum += p->data.durasi_detik; p = p->next; }
        cout << "Ringkasan: jumlah=" << n << ", total durasi=" << sum << " detik\n";
    }
};

void demo_week04_tambah_hapus() {
    cout << "\n-- DEMO MINGGU 4: tambah & hapus --\n";
    DaftarBerantai d;
    d.tambahAkhir(LaguNode(1, "Lagu Satu", 200));
    d.tambahAkhir(LaguNode(2, "Lagu Dua", 180));
    d.tambahAwal(LaguNode(0, "Pembuka", 90));
    d.cetak();
    cout << "Hapus id=2: " << (d.hapusById(2) ? "berhasil" : "gagal") << "\n";
    d.cetak();
}

void demo_week04_search_reverse() {
    cout << "\n-- DEMO: cari & balik --\n";
    DaftarBerantai d;
    for (int i = 1; i <= 6; ++i) d.tambahAkhir(LaguNode(i, "L" + std::to_string(i), 100 + i * 10));
    d.cetakRekursif();
    cout << "Balik iteratif:\n";
    d.balikIteratif();
    d.cetak();
    cout << "Balik rekursif:\n";
    d.balikRekursif();
    d.cetak();
    cout << "Index dari id=4: " << d.indexOfId(4) << "\n";
}

void demo_week04_dedup_sort_concat() {
    cout << "\n-- DEMO: remove duplicates, sort, concat --\n";
    DaftarBerantai a;
    a.tambahAkhir(LaguNode(3,"A",100));
    a.tambahAkhir(LaguNode(1,"B",110));
    a.tambahAkhir(LaguNode(3,"A-kembar",100));
    a.tambahAkhir(LaguNode(2,"C",120));
    cout << "Sebelum dedup:\n"; a.cetak();
    a.removeDuplicates();
    cout << "Setelah dedup:\n"; a.cetak();
    cout << "Sort berdasarkan id:\n";
    a.sortById();
    a.cetak();

    DaftarBerantai b;
    b.tambahAkhir(LaguNode(10,"X",90));
    b.tambahAkhir(LaguNode(11,"Y",95));
    cout << "Gabungkan a dan b (pindah node b ke a):\n";
    a.concatMove(b);
    a.cetak();
}

void demo_week04_array_conversion() {
    cout << "\n-- DEMO: konversi ke array & ringkasan --\n";
    DaftarBerantai d;
    d.tambahAkhir(LaguNode(5,"Alpha",200));
    d.tambahAkhir(LaguNode(6,"Beta",150));
    int n = 0;
    LaguNode* arr = d.toArray(n);
    cout << "Array hasil toArray (n=" << n << "):\n";
    for (int i = 0; i < n; ++i) cout << " - " << arr[i].id << " " << arr[i].judul << "\n";
    delete[] arr;
    d.ringkasan();
}

void demo_week04_all() {
    cout << "=== DEMO MINGGU 4 ===\n";
    demo_week04_tambah_hapus();
    demo_week04_search_reverse();
    demo_week04_dedup_sort_concat();
    demo_week04_array_conversion();
    cout << "=== SELESAI DEMO MINGGU 4 ===\n";
}
