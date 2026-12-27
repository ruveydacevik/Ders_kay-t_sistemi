// Neval Yılmaz | Tarih: 26.12.2026
#include "Department.h"
#include "Course.h"
#include "User.h"
#include "Student.h"
#include "Instructor.h"
#include <iostream>

Department::Department(const std::string& name) : name(name) {
    if (name.empty())
        throw std::string("Bolum adi bos olamaz.");
}

//önce dersleri sonra kullanıcıları siler.
Department::~Department() {
    for (Course* c : courses)
        delete c;
    for (User* u : users)
        delete u;
}

const std::string& Department::getName() const { return name; }
const std::vector<User*>& Department::getUsers() const { return users; }
const std::vector<Course*>& Department::getCourses() const { return courses; }

void Department::addUser(User* u) {
    if (u == nullptr)
        throw std::string("Kullanici bos olamaz.");
    for (User* existing : users)
        if (existing->getID() == u->getID())
            throw std::string("Kullanici kimligi zaten mevcut.");
    users.push_back(u);
}

void Department::addCourse(Course* c) {
    if (c == nullptr)
        throw std::string("Ders bos olamaz.");
    for (Course* existing : courses)
        if (existing->getID() == c->getID())
            throw std::string("Ders kimligi zaten mevcut.");

    // Dersi veren öğretim elemanı bölümde kayıtlı olmalı.
    if (!hasUser(c->getInstructor()))
        throw std::string("Ogretim elemani bolumde kayitli degil.");

    courses.push_back(c);
}

User* Department::login(const std::string& user, const std::string& pass) const {
    for (User* u : users)
        if (u->checkAccount(user, pass))
            return u;
    throw std::string("Kullanici adi veya sifre hatali.");
}

Course* Department::findCourse(int courseID) const {
    for (Course* c : courses)
        if (c->getID() == courseID)
            return c;
    throw std::string("Ders bulunamadi.");
}

// Bir öğrencinin kayıtlı olduğu bütün derslerin kredileri toplanır.
// Grading ve Finalized dersler de dönem toplamına dahildir.
int Department::totalCredits(int studentID) const {
    int total = 0;
    for (Course* c : courses) {
        if (c->isEnrolled(studentID))
            total += c->getCredits();
    }
    return total;
}

// Kullanıcının gerçekten bu bölüme ait olup olmadığını kontrol eder.
bool Department::hasUser(const User* u) const {
    for (User* existing : users) {
        if (existing == u)
            return true;
    }
    return false;
}

// Bölüm kredi sınırını, Course ise durum, tekrar kayıt ve kapasiteyi denetler.
void Department::enroll(Student* s, int courseID) {
    if (s == nullptr || !hasUser(s))
        throw std::string("Ogrenci bolumde kayitli degil.");
    Course* c = findCourse(courseID);
    // Zaten kayıtlıysa kredi hatası yerine Course doğru mesajı versin.
    if (!c->isEnrolled(s->getID()) &&
        totalCredits(s->getID()) + c->getCredits() > s->getMaxCredits())
        throw std::string("Ogrencinin maksimum kredi siniri asiliyor.");
    c->enroll(s);
}

void Department::drop(int studentID, int courseID) {
    findCourse(courseID)->drop(studentID);
}

void Department::listCourses() const {
    std::cout << "\n" << name << " - Ders Listesi\n";
    if (courses.empty()) {
        std::cout << "Henuz ders bulunmuyor.\n";
        return;
    }
    std::cout << "ID | Ders adi | Kredi | Kayit/Kapasite | Durum | Ogretim elemani\n";
    for (Course* c : courses)
        c->printProperties();
}
