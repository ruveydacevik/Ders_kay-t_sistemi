#include "Instructor.h"
#include <iostream>
#include <limits>

Instructor::Instructor(int userID, const std::string& name,
                       const std::string& username, const std::string& password,
                       const std::string& title)
    : User(userID, name, username, password), title(title) {}

Instructor::~Instructor() = default;

std::string Instructor::getTitle() const {
    return title;
}

std::string Instructor::getRole() const {
    return "Instructor";
}

void Instructor::showMenu(Department& dept) {
    (void)dept; 

    int choice = 0;
    do {
        std::cout << "\\n===== OGRETIM ELEMANI MENUSU =====\\n"
                  << "1. Derslerimi goster\\n"
                  << "2. Degerlendirme ekle\\n"
                  << "3. Notlandirma politikasini degistir\\n"
                  << "4. Not girisini baslat\\n"
                  << "5. Not gir\\n"
                  << "6. Notlari kesinlestir\\n"
                  << "7. Not listesini goster\\n"
                  << "8. Oturumu kapat\\n"
                  << "Seciminiz: ";

        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\\n');
            choice = 0;
        }

        switch (choice) {
        case 1:
            std::cout << "Ogretim elemaninin dersleri listelenecek.\\n";
            break;
        case 2:
            std::cout << "Course::addAssessment islemiyle baglanacak.\\n";
            break;
        case 3:
            std::cout << "Course::setPolicy islemiyle baglanacak.\\n";
            break;
        case 4:
            std::cout << "Course::startGrading islemiyle baglanacak.\\n";
            break;
        case 5:
            std::cout << "Course::enterScore islemiyle baglanacak.\\n";
            break;
        case 6:
            std::cout << "Course::finalizeGrades islemiyle baglanacak.\\n";
            break;
        case 7:
            std::cout << "Course::printGradeList islemiyle baglanacak.\\n";
            break;
        case 8:
            std::cout << "Oturum kapatiliyor...\\n";
            break;
        default:
            std::cout << "Gecersiz secim. Lutfen tekrar deneyin.\\n";
        }
    } while (choice != 8);
}

void Instructor::printProperties() const {
    User::printProperties();
    std::cout << "Akademik unvan: " << title << '\\n';
}
