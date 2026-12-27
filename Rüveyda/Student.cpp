// Ogrenci: Ruveyda Cevik
// Tarih: 27.12.2026

#include "Student.h"
#include "Menu.h"
#include "Department.h"
#include "Course.h"
#include <iomanip>
#include <iostream>
#include <limits>
#include <string>

static int readCourseID() {
    int id;
    while (true) {
        std::cout << "Ders kimligi: ";
        if (std::cin >> id) return id;
        if (std::cin.eof()) return -1;
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Lutfen sayi giriniz.\n";
    }
}

// Menu islemlerindeki string ve std::exception hatalarini tek yerden yakalar.
static void runSafe(void (*fn)(Department&, Student&), Department& dept, Student& student) {
    try {
        fn(dept, student);
    } catch (const std::string& error) {
        std::cout << "Islem yapilamadi: " << error << '\n';
    } catch (const std::exception& error) {
        std::cout << "Islem yapilamadi: " << error.what() << '\n';
    }
}

static void actionListCourses(Department& dept, Student&) {
    dept.listCourses();
}

static void actionEnroll(Department& dept, Student& student) {
    int id = readCourseID();
    if (id < 0) return;
    dept.enroll(&student, id);
    std::cout << "Derse kayit basarili.\n";
}

static void actionDrop(Department& dept, Student& student) {
    int id = readCourseID();
    if (id < 0) return;
    dept.drop(student.getID(), id);
    std::cout << "Ders kaydi silindi.\n";
}

static void actionShowCourses(Department& dept, Student& student) {
    bool found = false;
    int totalCredits = 0;

    for (Course* course : dept.getCourses()) {
        if (!course) continue;
        for (const Enrollment& e : course->getEnrollments()) {
            if (e.getStudent() && e.getStudent()->getID() == student.getID()) {
                found = true;
                totalCredits += course->getCredits();

                std::cout << course->getID() << " - " << course->getName()
                          << " (" << course->getCredits() << " kredi, "
                          << course->getStatusName() << ")";

                if (course->getStatus() == CourseStatus::Finalized) {
                    std::cout << " | Ortalama: " << std::fixed << std::setprecision(2)
                              << e.getAverage() << " | Sonuc: " << e.getLetterGrade();
                }
                std::cout << '\n';
            }
        }
    }

    if (!found) {
        std::cout << "Henuz bir derse kayitli degilsiniz.\n";
    } else {
        std::cout << "Toplam kredi: " << totalCredits << " / " << student.getMaxCredits() << '\n';
    }
}

Student::Student(int userID, const std::string& name,
                 const std::string& username, const std::string& password,
                 int maxCredits)
    : User(userID, name, username, password), maxCredits(maxCredits) {
    if (maxCredits <= 0) this->maxCredits = 30;
}

Student::~Student() {}

int Student::getMaxCredits() const { return maxCredits; }
std::string Student::getRole() const { return "Student"; }

void Student::showMenu(Department& dept) {
    Menu menu("OGRENCI MENUSU");

    menu.addItem(1, "Dersleri listele", [&]() { runSafe(actionListCourses, dept, *this); });
    menu.addItem(2, "Derse kaydol", [&]() { runSafe(actionEnroll, dept, *this); });
    menu.addItem(3, "Dersi birak", [&]() { runSafe(actionDrop, dept, *this); });
    menu.addItem(4, "Derslerimi ve notlarimi goster", [&]() { runSafe(actionShowCourses, dept, *this); });
    menu.addItem(5, "Oturumu kapat", []() {
        std::cout << "Oturum kapatiliyor...\n";
    }, true);

    menu.run();
}

void Student::printProperties() const {
    User::printProperties();
    std::cout << "Maksimum kredi: " << maxCredits << '\n';
}