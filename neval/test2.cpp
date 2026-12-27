// Neval Yılmaz | Tarih: 27.12.2026

#include "Department.h"
#include "Course.h"
#include "Student.h"
#include "Instructor.h"
#include "LetterGrading.h"
#include <cassert>
#include <iostream>
#include <memory>

// Hatali islemleri test eder.
template <typename F>
void expectError(F operation) {
    bool caught = false;
    try { operation(); }
    catch (const std::string&) { caught = true; }
    assert(caught);
}

int main() {
    LetterGrading policy;
    Department dept("Bilgisayar Muhendisligi");

    auto* i = new Instructor(1, "Dr. A", "hoca1", "12345", "Dr.");
    auto* s1 = new Student(1001, "Ali Kaya", "1001", "12345", 6);
    auto* s2 = new Student(1002, "Ayse Demir", "1002", "12345", 30);
    dept.addUser(i);
    dept.addUser(s1);
    dept.addUser(s2);

    auto* c1 = new Course(101, "OOP I", 4, 1, i, &policy);
    auto* c2 = new Course(102, "Matematik", 3, 5, i, &policy);
    dept.addCourse(c1);
    dept.addCourse(c2);

    // Ders arama ve kullanici adi kontrolu
    assert(dept.findCourse(101) == c1);
    auto duplicate = std::make_unique<Student>(1003, "Tekrar", "1001", "12345");
    expectError([&] { dept.addUser(duplicate.get()); duplicate.release(); });

    // Kayit ve kredi kontrolleri
    dept.enroll(s1, 101);
    assert(c1->isEnrolled(1001) && dept.totalCredits(1001) == 4);
    expectError([&] { dept.enroll(s1, 101); }); // Tekrar kayit
    expectError([&] { dept.enroll(s2, 101); }); // Kapasite
    expectError([&] { dept.enroll(s1, 102); }); // Kredi siniri
    expectError([&] { c2->enroll(s1); });      // Dogrudan kayit
    assert(c1->getEnrollmentCount() == 1 && c2->getEnrollmentCount() == 0);

    // Ders birakma
    dept.drop(1001, 101);
    assert(!c1->isEnrolled(1001) && dept.totalCredits(1001) == 0);

    // Enrollment testi
    Enrollment e(s1, 1);
    assert(e.getStudent() == s1 && e.getScores()[0] == 0.0);
    e.setScore(0, 75);
    assert(e.getScores()[0] == 75);
    dept.listCourses();

    std::cout << "\nTum ders ve kayit testleri basarili.\n";
    return 0;
}