//Ogrenci: Ruveyda Cevik
//Tarih: 25.12.2026

#ifndef MENU_H
#define MENU_H

#include <functional>
#include <string>
#include <vector>

struct MenuItem {
    int id;
    std::string label;
    std::function<void()> action;
    bool exitAfter = false;
};

class Menu {
private:
    std::string title;
    std::vector<MenuItem> items;

    const MenuItem* findItem(int id) const;

public:
    explicit Menu(const std::string& title);

    void addItem(int id, const std::string& label,
                 std::function<void()> action = nullptr,
                 bool exitAfter = false);

    void run();
};

#endif