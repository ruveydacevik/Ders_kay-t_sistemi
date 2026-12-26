//Ogrenci: Ruveyda Cevik
//Tarih: 25.12.2026

#include "Instructor.h"
#include "Menu.h"
#include <iostream>

Instructor::Instructor(int userID, const std::string& name,
                       const std::string& username, const std::string& password,
                       const std::string& title)
    : User(userID, name, username, password), title(title) {}

Instructor::~Instructor(){}

std::string Instructor::getTitle() const {
    return title;
}

std::string Instructor::getRole() const {
    return "Instructor";
}

void Instructor::showMenu(Department& dept) {
    (void)dept;// Department baglantisi tamamlanana kadar derleyici uyarisini onler

    Menu menu("OGRETIM ELEMANI MENUSU");
    menu.addItem(1, "Derslerimi goster", []() {
        std::cout << "Ogretim elemaninin dersleri listelenecek.\n";
    });
    menu.addItem(2, "Degerlendirme ekle", []() {
        std::cout << "Course::addAssessment islemiyle baglanacak.\n";
    });
    menu.addItem(3, "Notlandirma politikasini degistir", []() {
        std::cout << "Course::setPolicy islemiyle baglanacak.\n";
    });
    menu.addItem(4, "Not girisini baslat", []() {
        std::cout << "Course::startGrading islemiyle baglanacak.\n";
    });
    menu.addItem(5, "Not gir", []() {
        std::cout << "Course::enterScore islemiyle baglanacak.\n";
    });
    menu.addItem(6, "Notlari kesinlestir", []() {
        std::cout << "Course::finalizeGrades islemiyle baglanacak.\n";
    });
    menu.addItem(7, "Not listesini goster", []() {
        std::cout << "Course::printGradeList islemiyle baglanacak.\n";
    });
    menu.addItem(8, "Oturumu kapat", []() {
        std::cout << "Oturum kapatiliyor...\n";
    }, true);// Secildiginde menuden cikar

    menu.run();
}

void Instructor::printProperties() const {
    User::printProperties();
    std::cout << "Akademik unvan: " << title << '\n';
}