//Ogrenci: Ruveyda Cevik
//Tarih: 25.12.2026

#include "Student.h"
#include "Instructor.h"
#include <cassert>
#include <iostream>

int main() {

    std::cout << "=== Kullanici ve Giris Sistemi Testi ===\n\n";
    
    Student student(1001, "Ali Kaya", "akaya", "12345", 30);
    Instructor instructor(2001, "Ayse Yilmaz", "ayilmaz", "abcde", "Dr.");

    User* users[2] = { &student, &instructor };

    assert(student.checkAccount("akaya", "12345"));
    assert(!student.checkAccount("akaya", "wrong"));
    assert(instructor.checkAccount("ayilmaz", "abcde"));
    assert(student.getMaxCredits() == 30);

    for (User* user : users) {
        user->printProperties();
        std::cout << "Rol: " << user->getRole() << "\n";
    }

    std::cout << "\nTum kullanici testleri basarili.\n";
    return 0;
}
