//Ogrenci: Ruveyda Cevik
//Tarih: 25.12.2026

#ifndef MENU_H
#define MENU_H

#include <functional>
#include <string>
#include <vector>

struct MenuItem {
    int id; //secim numarası
    std::string label; //secenek metni
    std::function<void()> action; //// Secim yapildiginda calistirilacak islem
    bool exitAfter = false; //true ise bu secenek calistiktan sonra menu dongusu biter.
};

class Menu {
private:
    std::string title; //menunun baslıgı
    std::vector<MenuItem> items; // menudeki tum secenekler

    const MenuItem* findItem(int id) const;

public:
 Menu(const std::string& title);

//menuye yeni secenek ekler.
    void addItem(int id, const std::string& label,
                 std::function<void()> action = nullptr,
                 bool exitAfter = false);

//menuyu ekrana basar,girisi dogrular ve secili aksiyonu calistirir.                 
    void run();
};

#endif