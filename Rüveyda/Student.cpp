#include "Student.h"
#include <iostream>
#include <limits>

Student::Student(int userID, const std::string& name,
                 const std::string& username, const std::string& password,
                 int maxCredits)
    : User(userID, name, username, password), maxCredits(maxCredits) {
    if (maxCredits <= 0) {
        this->maxCredits = 30;
    }
}

Student::~Student() = default;

int Student::getMaxCredits() const {
    return maxCredits;
}

std::string Student::getRole() const {
    return "Student";
}

void Student::showMenu(Department& dept) {
    (void)dept; 

    int choice = 0;
    do {
        std::cout << "\\n===== OGRENCI MENUSU =====\\n"
                  << "1. Dersleri listele\\n"
                  << "2. Derse kaydol\\n"
                  << "3. Dersi birak\\n"
                  << "4. Derslerimi ve notlarimi goster\\n"
                  << "5. Oturumu kapat\\n"
                  << "Seciminiz: ";

        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\\n');
            choice = 0;
        }

        switch (choice) {
        case 1:
            std::cout << "Ders listeleme islemi Department entegrasyonunda baglanacak.\\n";
            break;
        case 2:
            std::cout << "Derse kayit islemi Department::enroll ile baglanacak.\\n";
            break;
        case 3:
            std::cout << "Dersten ayrilma islemi Course::drop ile baglanacak.\\n";
            break;
        case 4:
            std::cout << "Kayit ve not goruntuleme islemi entegrasyonda baglanacak.\\n";
            break;
        case 5:
            std::cout << "Oturum kapatiliyor...\\n";
            break;
        default:
            std::cout << "Gecersiz secim. Lutfen tekrar deneyin.\\n";
        }
    } while (choice != 5);
}

void Student::printProperties() const {
    User::printProperties();
    std::cout << "Maksimum kredi: " << maxCredits << '\\n';
}
