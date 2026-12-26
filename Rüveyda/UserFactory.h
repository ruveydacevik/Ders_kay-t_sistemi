// Yazan: Ruveyda Cevik
// Tarih: 26.12.2026

#ifndef USER_FACTORY_H
#define USER_FACTORY_H

#include "Instructor.h"
#include "Student.h"
#include <string>
#include <vector>

class UserFactory {
private:
    std::vector<int> ids;               // Daha once uretilen kullanici ID'leri
    std::vector<std::string> usernames; // Daha once uretilen kullanici adlari

    bool isUnique(int id, const std::string& username) const;

public:
    Student* createStudent(int id, const std::string& name,
                           const std::string& username, const std::string& password,
                           int maxCredits = 30);

    Instructor* createInstructor(int id, const std::string& name,
                                 const std::string& username, const std::string& password,
                                 const std::string& title);
};

#endif