// Neval Yılmaz | Tarih: 27.12.2026

#include "Department.h"
#include "Course.h"
#include "Student.h"
#include "Instructor.h"
#include "LetterGrading.h"
#include "Exam.h"
#include "Homework.h"
#include <cassert>
#include <iostream>
#include <memory>
#include <exception>

// Hatali islemleri test eder.
template <typename F>
void expectError(F operation) {
    bool caught = false;

    try { operation(); }
    catch (const std::string&) { caught = true; }
    catch (const std::exception&) { caught = true; }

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

    auto duplicate = std::make_unique<Student>(
        1003, "Tekrar", "1001", "12345");

    expectError([&] {
        dept.addUser(duplicate.get());
        duplicate.release();
    });

    // Kayit ve kredi kontrolleri
    dept.enroll(s1, 101);

    assert(c1->isEnrolled(1001) &&
           dept.totalCredits(1001) == 4);

    expectError([&] { dept.enroll(s1, 101); }); // Tekrar kayit
    expectError([&] { dept.enroll(s2, 101); }); // Kapasite
    expectError([&] { dept.enroll(s1, 102); }); // Kredi siniri
    expectError([&] { c2->enroll(s1); });      // Dogrudan kayit

    assert(c1->getEnrollmentCount() == 1 &&
           c2->getEnrollmentCount() == 0);

    // Ders birakma
    dept.drop(1001, 101);

    assert(!c1->isEnrolled(1001) &&
           dept.totalCredits(1001) == 0);

    // Enrollment testi
    Enrollment e(s1, 1);

    assert(e.getStudent() == s1 &&
           e.getScores()[0] == 0.0);

    e.setScore(0, 75);
    assert(e.getScores()[0] == 75);

    dept.listCourses();

    // Degerlendirme ekleme
    dept.enroll(s1, 101);

    c1->addAssessment(new Exam("Vize", 30));
    c1->addAssessment(new Homework("Odev", 20, 10));

    // Toplam agirlik 100 olmadan not girisi baslamamali.
    expectError([&] { c1->startGrading(); });

    c1->addAssessment(new Exam("Final", 50, 40));

    // Not girisini baslatma
    c1->startGrading();
    assert(c1->getStatus() == CourseStatus::Grading);

    // Not girme
    c1->enterScore(1001, 0, 70);
    c1->enterScore(1001, 1, 8);
    c1->enterScore(1001, 2, 60);

    // Gecersiz not kontrolu
    expectError([&] { c1->enterScore(1001, 1, 11); });
    assert(c1->getEnrollments()[0].getScores()[1] == 8);

    // Ortalama hesaplama
    Enrollment result = c1->getEnrollments()[0];
    assert(result.calculateAverage(c1->getAssessments()) == 67.0);

    // Notlari kesinlestirme
    c1->finalizeGrades();

    assert(c1->getStatus() == CourseStatus::Finalized);
    assert(c1->getEnrollments()[0].getAverage() == 67.0);
    assert(c1->getEnrollments()[0].getLetterGrade() == "DC");

    // Kesinlesen not degistirilemez.
    expectError([&] { c1->enterScore(1001, 0, 100); });

    c1->printGradeList();

    std::cout << "\nTum ders ve kayit testleri basarili.\n";

    return 0;
}