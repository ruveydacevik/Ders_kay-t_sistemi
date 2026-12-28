//Ogrenci: Ruveyda Cevik
//Tarih: 25.12.2026

#include "Menu.h"
#include <iostream>
#include <limits>

Menu::Menu(const std::string& title) : title(title) {}

// Menuye yeni bir secenek ekler
void Menu::addItem(int id, const std::string& label,
                   std::function<void()> action, bool exitAfter) {
                    // Yeni secenegi listenin sonuna ekler
    items.push_back(MenuItem{id, label, std::move(action), exitAfter});
}

// Verilen id'ye sahip menu ogesini arar; bulunamazsa nullptr dondurur.
const MenuItem* Menu::findItem(int id) const {
    for (const auto& item : items) {
        if (item.id == id) {
            return &item; // Eslesen ogeyi bul ve adresini dondur.
        }
    }
    return nullptr;
}

void Menu::run() {
    bool running = true; // Cikis secenegi gelene kadar donguyu acik tutar.

    while (running) {

        // Menu basligini ve tum secenekleri ekrana yazar.
        std::cout << "\n===== " << title << " =====\n";
        for (const auto& item : items) {
            std::cout << item.id << ". " << item.label << '\n';
        }
        std::cout << "Seciminiz: ";

        int choice = 0;

        //sayisal olmayan giriste akisi toparlayip girise geri döner.
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');// Hatali girdiyi temizle.
            std::cout << "Gecersiz secim. Lutfen tekrar deneyin.\n";
            continue;
        }

        // Kullanicinin girdigi numaraya karsilik gelen menu maddesini bul.
        const MenuItem* selected = findItem(choice);
        if (!selected) {
            std::cout << "Gecersiz secim. Lutfen tekrar deneyin.\n";
            continue;
        }

        //tanimli aksiyon varsa calistir.
        if (selected->action) {
            selected->action();
        }

        //cikis maddesi secildiyse menu dongusunu sonlandır.
        if (selected->exitAfter) {
            running = false;
        }
    }
}