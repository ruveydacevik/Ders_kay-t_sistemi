// Neval Yılmaz | Tarih: 26.12.2026
#include "Department.h"
#include "Course.h"
#include "User.h"
#include "Student.h"
#include "Instructor.h"
#include <iostream>

// Verilen ID'ye sahip nesneyi arar.
template <typename T>
T* findByID(const std::vector<T*>& items, int id) {
    for (T* item : items)
        if (item->getID() == id)
            return item;

    return nullptr;
}

// Yeni bolum olusturur.
Department::Department(const std::string& name) : name(name) {
    if (name.empty())
        throw std::string("Bolum adi bos olamaz.");
}

// Once dersleri sonra kullanicilari siler.
Department::~Department() {
    for (Course* c : courses)
        delete c;
    for (User* u : users)
        delete u;
}

const std::string& Department::getName() const { return name; }
const std::vector<User*>& Department::getUsers() const { return users; }
const std::vector<Course*>& Department::getCourses() const { return courses; }

// Ogrenci veya ogretim gorevlisi ekler.
void Department::addUser(User* u) {
    if (u == nullptr)
        throw std::string("Kullanici bos olamaz.");

    for (User* existing : users) {
        if (existing->getID() == u->getID())
            throw std::string(
                "Kullanici kimligi zaten mevcut."
            );

        if (existing->getUsername() == u->getUsername())
            throw std::string(
                "Kullanici adi zaten mevcut."
            );
    }

    users.push_back(u);
}

// Ders ekler.
void Department::addCourse(Course* c) {
    if (c == nullptr)
        throw std::string("Ders bos olamaz.");
    for (Course* existing : courses)
        if (existing->getID() == c->getID())
            throw std::string("Ders kimligi zaten mevcut.");

    // Dersi veren ogretim elemani bolumde kayitli olmali.
    if (!hasUser(c->getInstructor()))
        throw std::string("Ogretim elemani bolumde kayitli degil.");

    if (c->department != nullptr)
    throw std::string("Ders zaten bir bolume eklenmis.");

    courses.push_back(c);
    c->department = this;
}

// Kullanicinin sisteme girisi.
User* Department::login(const std::string& user, const std::string& pass) const {
    for (User* u : users)
        if (u->checkAccount(user, pass))
            return u;
    throw std::string("Kullanici adi veya sifre hatali.");
}

// ID numarasina gore ders arar.
Course* Department::findCourse(int courseID) const {
    Course* c = findByID(courses, courseID);

    if (c == nullptr)
        throw std::string("Ders bulunamadi.");

    return c;
}

// Bir ogrencinin kayitli oldugu butun derslerin kredileri toplanir.
int Department::totalCredits(int studentID) const {
    int total = 0;
    for (Course* c : courses) {
        if (c->isEnrolled(studentID))
            total += c->getCredits();
    }
    return total;
}

// Kullanici bu bolumde mi
bool Department::hasUser(const User* u) const {
    for (User* existing : users) {
        if (existing == u)
            return true;
    }
    return false;
}

// Ogrenciyi bolume ait derse kaydeder.
void Department::enroll(Student* s, int courseID) {
    if (s == nullptr || !hasUser(s))
        throw std::string("Ogrenci bolumde kayitli degil.");
    Course* c = findCourse(courseID);
    // Zaten kayıtlıysa kredi hatası yerine Course doğru mesajı versin.
    if (!c->isEnrolled(s->getID()) &&
        totalCredits(s->getID()) + c->getCredits() > s->getMaxCredits())
        throw std::string("Ogrencinin maksimum kredi siniri asiliyor.");
    c->enrollInternal(s);
}

// Ogrenciyi dersten alir.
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
