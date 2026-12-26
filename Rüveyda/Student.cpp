//Ogrenci: Ruveyda Cevik
//Tarih: 25.12.2026

#include "Student.h"
#include "Menu.h"
#include <iostream>

Student::Student(int userID, const std::string& name,
                 const std::string& username, const std::string& password,
                 int maxCredits)
    : User(userID, name, username, password), maxCredits(maxCredits) {
// Gecersiz kredi limiti gelirse varsayilan 30 kredi atanir
    if (maxCredits <= 0) {
        this->maxCredits = 30;
    }
}

Student::~Student(){}

int Student::getMaxCredits() const {
    return maxCredits;
}

std::string Student::getRole() const {
    return "Student";
}

void Student::showMenu(Department& dept) {
    (void)dept;// Department baglantisi tamamlanana kadar derleyici uyarisini onler

    Menu menu("OGRENCI MENUSU");
    
    menu.addItem(1, "Dersleri listele", []() {
        std::cout << "Ders listeleme islemi Department entegrasyonunda baglanacak.\n";
    });
    menu.addItem(2, "Derse kaydol", []() {
        std::cout << "Derse kayit islemi Department::enroll ile baglanacak.\n";
    });
    menu.addItem(3, "Dersi birak", []() {
        std::cout << "Dersten ayrilma islemi Course::drop ile baglanacak.\n";
    });
    menu.addItem(4, "Derslerimi ve notlarimi goster", []() {
        std::cout << "Kayit ve not goruntuleme islemi entegrasyonda baglanacak.\n";
    });
    menu.addItem(5, "Oturumu kapat", []() {
        std::cout << "Oturum kapatiliyor...\n";
    }, true);//secildiginde menuden cikar.

    menu.run();
}

void Student::printProperties() const {
    User::printProperties();
    std::cout << "Maksimum kredi: " << maxCredits << '\n';
}