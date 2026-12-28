// Yazan: Ruveyda Cevik
// Tarih: 26.12.2026
#include "UserFactory.h"
#include <iostream>

// ID ve kullanici adinin daha once eklenip eklenmedigini kontrol eder
bool UserFactory::isUnique(int id, const std::string& username) const {
    for (int i : ids) {
        if (i == id) return false;// Ayni ID daha once uretilmis.
    }
    for (const std::string& u : usernames) {
        if (u == username) return false; // Ayni kullanici adi daha once alinmis.
    }
    return true;
}

// Benzersizlik saglanirsa yeni Student nesnesi olusturur; aksi halde nullptr dondurur.
Student* UserFactory::createStudent(int id, const std::string& name,
                                    const std::string& username,
                                    const std::string& password,
                                    int maxCredits) {
    if (!isUnique(id, username)) {
        std::cout << "Hata: Bu ID veya kullanici adi zaten kullaniliyor.\n";
        return nullptr;
    }
    ids.push_back(id);
    usernames.push_back(username);
    return new Student(id, name, username, password, maxCredits);
}

// Benzersizlik saglanirsa yeni Instructor nesnesi olusturur; aksi halde nullptr dondurur.
Instructor* UserFactory::createInstructor(int id, const std::string& name,
                                          const std::string& username,
                                          const std::string& password,
                                          const std::string& title) {
    if (!isUnique(id, username)) {
        std::cout << "Hata: Bu ID veya kullanici adi zaten kullaniliyor.\n";
        return nullptr;
    }
    ids.push_back(id); // Yeni ID'yi takip listesine kaydet.
    usernames.push_back(username); // Yeni kullanici adini takip listesine kaydet.
    return new Instructor(id, name, username, password, title);
}