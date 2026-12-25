//Ogrenci: Ruveyda Cevik
//Tarih: 25.12.2026

#include "Menu.h"
#include <iostream>
#include <limits>

Menu::Menu(const std::string& title) : title(title) {}

void Menu::addItem(int id, const std::string& label,
                   std::function<void()> action, bool exitAfter) {
    items.push_back(MenuItem{id, label, std::move(action), exitAfter});
}

const MenuItem* Menu::findItem(int id) const {
    for (const auto& item : items) {
        if (item.id == id) {
            return &item;
        }
    }
    return nullptr;
}

void Menu::run() {
    bool running = true;

    while (running) {
        std::cout << "\n===== " << title << " =====\n";
        for (const auto& item : items) {
            std::cout << item.id << ". " << item.label << '\n';
        }
        std::cout << "Seciminiz: ";

        int choice = 0;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Gecersiz secim. Lutfen tekrar deneyin.\n";
            continue;
        }

        const MenuItem* selected = findItem(choice);
        if (!selected) {
            std::cout << "Gecersiz secim. Lutfen tekrar deneyin.\n";
            continue;
        }

        if (selected->action) {
            selected->action();
        }

        if (selected->exitAfter) {
            running = false;
        }
    }
}