#include <iostream>

void demo_week01();
void demo_week02_all();

int main() {
    while (true) {
        std::cout << "\n=== Music App Demo (sederhana) ===\n"
                  << "1) Run Week 1 demo (Class & Rekursif)\n"
                  << "2) Run Week 2 demo (Array Statis)\n"
                  << "3) Run both (Integration)\n"
                  << "4) Exit\n"
                  << "Choose: ";
        int opt = 0;
        if (!(std::cin >> opt)) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Input tidak valid\n";
            continue;
        }
    if (opt == 1) demo_week01();
    else if (opt == 2) demo_week02_all();
    else if (opt == 3) { demo_week02_all(); demo_week01(); }
        else if (opt == 4) break;
        else std::cout << "Pilihan tidak dikenal\n";
    }
    return 0;
}
