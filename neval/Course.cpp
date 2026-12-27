// Neval Yılmaz | Tarih: 26.12.2026
#include "Course.h"
#include "Department.h"
#include "Student.h"
#include "Instructor.h"
#include "Assessment.h"
#include "GradingPolicy.h"
#include <iostream>

// Yeni ders nesnesi olusturur ve hatali ders olusumunu engeller.
Course::Course(int courseID, const std::string& name,
               int credits, int capacity,
               Instructor* instructor,
               GradingPolicy* policy)
    : courseID(courseID), name(name), credits(credits),
      capacity(capacity), status(CourseStatus::Open),
      instructor(instructor), policy(policy),
      department(nullptr) {

    if (courseID <= 0 || name.empty() ||
        credits <= 0 || capacity <= 0)
        throw std::string("Gecersiz ders bilgisi.");

    if (instructor == nullptr || policy == nullptr)
        throw std::string(
            "Dersin ogretim elemani ve not politikasi olmalidir."
        );
}

// Degerlendirmeler dersle birlikte silinir.
Course::~Course() {
    for (Assessment* a : assessments)
        delete a;
}

int Course::getID() const { return courseID; }
const std::string& Course::getName() const { return name; }
int Course::getCredits() const { return credits; }
int Course::getCapacity() const { return capacity; }
int Course::getEnrollmentCount() const { return static_cast<int>(enrollments.size()); }
CourseStatus Course::getStatus() const { return status; }
Instructor* Course::getInstructor() const { return instructor; }
GradingPolicy* Course::getPolicy() const { return policy; }
const std::vector<Assessment*>& Course::getAssessments() const { return assessments; }
const std::vector<Enrollment>& Course::getEnrollments() const { return enrollments; }

std::string Course::getStatusName() const {
    switch (status) {
        case CourseStatus::Open: return "Open";
        case CourseStatus::Grading: return "Grading";
        case CourseStatus::Finalized: return "Finalized";
    }
    return "Unknown";
}

// Yapilicak islem mevcut duruma uygun mu
void Course::requireStatus(CourseStatus required) const {
    if (status != required)
        throw std::string("Bu islem dersin mevcut durumunda yapilamaz: " + getStatusName());
}

// Ogrenci kimligi uzerinden ders kaydinin olup olmadigina bakilir.
bool Course::isEnrolled(int studentID) const {
    for (const Enrollment& e : enrollments)
        if (e.getStudent()->getID() == studentID)
            return true;
    return false;
}

// Ogrencinin derse kaydi kontrol edilir.
Enrollment& Course::findEnrollment(int studentID) {
    for (Enrollment& e : enrollments)
        if (e.getStudent()->getID() == studentID)
            return e;
    throw std::string("Ogrenci bu derse kayitli degil.");
}

// Kayit islemini kredi kontrolu icin Department'a yonlendirir.
void Course::enroll(Student* s) {
    if (department == nullptr)
        throw std::string("Ders bolume eklenmemis.");

    department->enroll(s, courseID);
}

// Department kontrollerinden sonra ogrenciyi derse kaydeder.
void Course::enrollInternal(Student* s) {
    requireStatus(CourseStatus::Open);

    if (s == nullptr)
        throw std::string("Ogrenci bos olamaz.");

    if (isEnrolled(s->getID()))
        throw std::string("Ogrenci zaten bu derse kayitli.");

    if (getEnrollmentCount() >= capacity)
        throw std::string("Ders kapasitesi dolu.");

    enrollments.emplace_back(s, assessments.size());
}

// Ders yalnizca Open durumundayken ogrenci kaydi silinebilir.
void Course::drop(int studentID) {
    requireStatus(CourseStatus::Open);
    for (auto it = enrollments.begin(); it != enrollments.end(); ++it) {
        if (it->getStudent()->getID() == studentID) {
            enrollments.erase(it);
            return;
        }
    }
    throw std::string("Ogrenci bu derse kayitli degil.");
}

// Derse degerlendirme ekler.
void Course::addAssessment(Assessment* a) {
    requireStatus(CourseStatus::Open);
    if (a == nullptr)
        throw std::string("Degerlendirme bos olamaz.");
    double totalWeight = a->getWeight();
    if (totalWeight <= 0.0)
        throw std::string("Agirlik pozitif olmalidir.");

    for (Assessment* existing : assessments) {
        if (existing == a)
            throw std::string("Ayni degerlendirme zaten eklenmis.");
        totalWeight += existing->getWeight();
    }
    if (totalWeight > 100.0 + 1e-9)
        throw std::string("Toplam degerlendirme agirligi 100'u asamaz.");

    assessments.push_back(a);
    for (Enrollment& e : enrollments)
        e.appendScore();
}

// Dersin not degerlendirme politikasini degistirir.
void Course::setPolicy(GradingPolicy* p) {
    requireStatus(CourseStatus::Open);
    if (p == nullptr)
        throw std::string("Not politikasi bos olamaz.");
    policy = p;
}

// Not girme asamasi.
void Course::startGrading() {
    requireStatus(CourseStatus::Open);
    double totalWeight = 0.0;
    for (Assessment* a : assessments)
        totalWeight += a->getWeight();
    // Ondalik sayilarin temsilinden kaynaklanan cok kucuk hatalari tolere eder.
    double difference = totalWeight - 100.0;
    if (difference < -1e-9 || difference > 1e-9)
        throw std::string("Not girisi icin toplam agirlik 100 olmalidir.");
    status = CourseStatus::Grading;
}

// Not girer.
void Course::enterScore(int studentID, int index, double score) {
    requireStatus(CourseStatus::Grading);
    if (index < 0 || static_cast<unsigned int>(index) >= assessments.size())
        throw std::string("Gecersiz degerlendirme indeksi.");
    Enrollment& e = findEnrollment(studentID);
    assessments[index]->validateScore(score);
    e.setScore(index, score);
}

// Ogrencilerin ortalamalarini ve harf notlarini hesaplar, kesinlestirir.
void Course::finalizeGrades() {
    requireStatus(CourseStatus::Grading);
    for (Enrollment& e : enrollments) {
        bool passed = true;
        for (std::vector<Assessment*>::size_type i = 0; i < assessments.size(); ++i)
            if (!assessments[i]->isPassing(e.getScores()[i]))
                passed = false;

        double average = e.calculateAverage(assessments);
        e.setLetterGrade(policy->letterFor(average, passed));
    }
    status = CourseStatus::Finalized;
}

void Course::printProperties() const {
    std::cout << courseID << " | " << name << " | " << credits << " kredi | "
              << getEnrollmentCount() << "/" << capacity << " | "
              << getStatusName() << " | " << instructor->getName() << '\n';
}

void Course::printGradeList() const {
    auto oldFlags = std::cout.flags();
    auto oldPrecision = std::cout.precision();
    std::cout.flags(std::ios::dec | std::ios::skipws);

    std::cout << courseID << " " << name << " (" << getStatusName() << ")\n";
    std::cout << "No\tAd Soyad";
    for (Assessment* a : assessments)
        std::cout << '\t' << a->getName();
    std::cout << "\tOrtalama\tHarf\n";

    std::cout << std::fixed;
    std::cout.precision(2);

    for (const Enrollment& e : enrollments) {
        std::cout << e.getStudent()->getID() << '\t' << e.getStudent()->getName();
        for (double score : e.getScores())
            std::cout << '\t' << score;
        if (status == CourseStatus::Finalized)
            std::cout << '\t' << e.getAverage() << '\t' << e.getLetterGrade();
        else
            std::cout << "\t-\t-";
        std::cout << '\n';
    }

    std::cout.flags(oldFlags);
    std::cout.precision(oldPrecision);
}
