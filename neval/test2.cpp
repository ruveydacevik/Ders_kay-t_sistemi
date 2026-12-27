// Neval Yılmaz | Tarih: 26.12.2026
#include "Department.h"
#include "Course.h"
#include "Student.h"
#include "Instructor.h"
#include "Assessment.h"
#include "GradingPolicy.h"
#include <iostream>
#include <exception>
#include <memory>

class TestAssessment : public Assessment {
    double maxScore, denominator, minScore;
public:
    TestAssessment(const std::string& name, double weight, double maxScore,
                   double denominator, double minScore = 0.0)
        : Assessment(name, weight), maxScore(maxScore),
          denominator(denominator), minScore(minScore) {}
    double getMaxScore() const override { return maxScore; }
    double contribution(double score) const override {
        return getWeight() * score / denominator;
    }
    bool isPassing(double score) const override { return score >= minScore; }
};

class TestLetterPolicy : public GradingPolicy {
public:
    std::string letterFor(double a, bool passed) const override {
        if (!passed || a < 50) return "FF";
        if (a >= 90) return "AA";
        if (a >= 85) return "BA";
        if (a >= 80) return "BB";
        if (a >= 75) return "CB";
        if (a >= 70) return "CC";
        if (a >= 65) return "DC";
        if (a >= 60) return "DD";
        return "FD";
    }
};

class TestPassFailPolicy : public GradingPolicy {
public:
    std::string letterFor(double a, bool passed) const override {
        return passed && a >= 60 ? "YT" : "YZ";
    }
};

int testsPassed = 0;

void check(bool ok, const std::string& label) {
    if (!ok) throw std::string("TEST BASARISIZ: " + label);
    ++testsPassed;
    std::cout << "[OK] " << label << '\n';
}

// Her reddin exception ürettiğini kontrol eden template test fonksiyonu.
template <typename Operation>
void expectError(const std::string& label,
                 Operation operation) {
    try {
        operation();
    }
    catch (const std::string& e) {
        check(true, label + " -> " + e);
        return;
    }
    catch (const std::exception& e) {
        check(true, label + " -> " + e.what());
        return;
    }

    throw std::string("Hata bekleniyordu: " + label);
}

// Ekleme reddedilirse nesneyi test programı siler.
void addAssessment(Course& c, const std::string& name, double weight,
                   double maxScore, double denominator, double minScore = 0) {
    Assessment* a = new TestAssessment(name, weight, maxScore, denominator, minScore);
    try {
        c.addAssessment(a);
    } catch (...) {
        delete a;
        throw;
    }
}

int main() {
    try {
        TestLetterPolicy letter;
        TestPassFailPolicy passFail;
        Department dept("Bilgisayar Muhendisligi");

        Instructor* i1 = new Instructor( 1, "Dr. A", "hoca1", "12345", "Dr.");
        Instructor* i2 = new Instructor(2, "Dr. B", "hoca2", "12345", "Dr.");
        dept.addUser(i1);
        dept.addUser(i2);

        Student* s1 = new Student(1001, "Ali Kaya", "1001", "12345", 6);
        Student* s2 = new Student(1002, "Ayse Demir", "1002", "12345", 30);
        Student* s3 = new Student(1003, "Ece Yilmaz", "1003", "12345", 30);

        dept.addUser(s1);
        dept.addUser(s2);
        dept.addUser(s3);

        dept.addUser(new Student(1004, "Can Aydin", "1004", "12345", 30));
        dept.addUser(new Student(1005, "Deniz Ak", "1005", "12345", 30));

        Course* c1 = new Course(101, "OOP I", 4, 2, i1, &letter);
        Course* c2 = new Course(102, "Matematik", 2, 5, i2, &passFail);
        Course* c3 = new Course(103, "Fizik", 3, 5, i2, &letter);
        Course* c4 = new Course(104, "Algoritma", 3, 5, i1, &letter);
        dept.addCourse(c1);
        dept.addCourse(c2);
        dept.addCourse(c3);
        dept.addCourse(c4);

        check(dept.login("1001", "12345") == s1, "Giris");
        std::unique_ptr<Student> duplicate(new Student(1006, "Tekrar", "1001", "12345", 30));

        expectError("Tekrar kullanici adi", [&] {
            dept.addUser(duplicate.get());
            duplicate.release();
        });

        check(dept.getUsers().size() == 7 && dept.login("1001", "12345") == s1,"Tekrar kullanici adi reddedildi ve veri degismedi");
        expectError("Yanlis sifre", [&] { dept.login("1001", "yanlis"); });
        expectError("Bilinmeyen ders", [&] { dept.findCourse(999); });

        dept.enroll(s1, 101);
        check(c1->isEnrolled(1001) && dept.totalCredits(1001) == 4,
              "Basarili kayit ve toplam kredi");
        expectError("Tekrar kayit", [&] { dept.enroll(s1, 101); });
        check(c1->getEnrollmentCount() == 1, "Tekrar kayitta veri degismedi");

        dept.enroll(s2, 101);
        expectError("Kapasite dolu", [&] { dept.enroll(s3, 101); });
        check(c1->getEnrollmentCount() == 2 && dept.totalCredits(1003) == 0,
              "Kapasite hatasinda veri degismedi");

        dept.enroll(s1, 102);
        check(dept.totalCredits(1001) == 6, "Tam kredi siniri kabul edildi");
        expectError("Kredi siniri", [&] { dept.enroll(s1, 103); });
        expectError("Dogrudan Course::enroll kredi siniri", [&] {
             c3->enroll(s1); });
        check(dept.totalCredits(1001) == 6 && c3->getEnrollmentCount() == 0,
              "Kredi hatasinda veri degismedi");
        Student foreign(1234, "Dis ogrenci", "1234", "12345", 30);
        expectError("Bolume kayitli olmayan ogrenci", [&] { dept.enroll(&foreign, 103); });
        expectError("Dogrudan Course::enroll bolume kayitli olmayan ogrenci", [&] { c3->enroll(&foreign); });
        expectError("Bos ogrenci", [&] { c3->enroll(nullptr); });

        dept.drop(1001, 102);
        check(dept.totalCredits(1001) == 4 && !c2->isEnrolled(1001),
              "Ders birakildi, kredi azaldi");
        expectError("Kayitli olmayan dersi birakma", [&] { dept.drop(1001, 102); });
        c2->enroll(s1);
        check(dept.totalCredits(1001) == 6, "Dogrudan Course::enroll");
        dept.drop(1001, 102);

        // Önce öğrenci kaydı, sonra değerlendirme eklenmesi senaryosu.
        addAssessment(*c1, "Midterm", 30, 100, 100);
        addAssessment(*c1, "Homework", 20, 10, 10);
        check(c1->getEnrollments()[0].getScores().size() == 2,
              "Yeni degerlendirmeler not vektorunu buyuttu");
        expectError("Toplam agirlik 100 degil", [&] { c1->startGrading(); });
        expectError("Open durumda not girme", [&] { c1->enterScore(1001, 0, 70); });
        expectError("Agirlik 100'u asiyor", [&] { addAssessment(*c1, "Extra", 51, 100, 100); });
        check(c1->getStatus() == CourseStatus::Open &&
              c1->getAssessments().size() == 2 &&
              c1->getEnrollments()[0].getScores().size() == 2,
              "Reddedilen degerlendirme/not girisi veriyi degistirmedi");
        addAssessment(*c1, "Final", 50, 100, 100, 40);

        c1->startGrading();
        expectError("Grading durumunda kayit", [&] { dept.enroll(s3, 101); });
        expectError("Grading durumunda ders birakma", [&] { dept.drop(1002, 101); });
        expectError("Grading durumunda politika degisikligi", [&] { c1->setPolicy(&passFail); });
        expectError("Grading durumunda degerlendirme", [&] { addAssessment(*c1, "Extra", 1, 100, 100); });

        c1->enterScore(1001, 0, 70);
        c1->enterScore(1001, 1, 8);
        c1->enterScore(1001, 2, 60);
        expectError("10 uzerinden gecersiz not", [&] { c1->enterScore(1001, 1, 11); });
        expectError("Negatif indeks", [&] { c1->enterScore(1001, -1, 5); });
        check(c1->getEnrollments()[0].getScores()[1] == 8 &&
              c1->getEnrollments()[0].getScores()[0] == 70, "Gecersiz not eski notu degistirmedi");

        c1->enterScore(1002, 0, 85);
        c1->enterScore(1002, 1, 10);
        c1->enterScore(1002, 2, 35);
        c1->finalizeGrades();
        check(c1->getStatus() == CourseStatus::Finalized, "Notlar kesinlesti");
        check(c1->getEnrollments()[0].getAverage() == 67.0 &&
              c1->getEnrollments()[0].getLetterGrade() == "DC", "PDF ornegi: 67.00 DC");
        check(c1->getEnrollments()[1].getAverage() == 63.0 &&
              c1->getEnrollments()[1].getLetterGrade() == "FF", "Final alt siniri: 63.00 FF");
        expectError("Finalized durumunda not degistirme", [&] { c1->enterScore(1001, 0, 100); });
        expectError("Geriye durum gecisi", [&] { c1->startGrading(); });
        expectError("Finalized durumunda kayit", [&] { dept.enroll(s3, 101); });
        expectError("Finalized durumunda ders birakma", [&] { dept.drop(1001, 101); });
        check(dept.totalCredits(1001) == 4, "Kesinlesen ders kredide sayiliyor");

        // Bir ders önce değerlendirmelerini ekleyip sonra öğrenci alabilir.
        addAssessment(*c2, "Exam", 30, 100, 100);
        addAssessment(*c2, "Homework", 20, 10, 10);
        addAssessment(*c2, "Project", 50, 110, 100);
        dept.enroll(s3, 102);
        dept.enroll(s1, 102);
        check(c2->getEnrollments()[0].getScores().size() == 3, "Kayit aninda not vektoru");
        c2->startGrading();
        c2->enterScore(1003, 0, 100);
        c2->enterScore(1003, 1, 10);
        c2->enterScore(1003, 2, 110);
        c2->enterScore(1001, 0, 100); // diğer iki not girilmedi
        c2->finalizeGrades();
        check(c2->getEnrollments()[0].getAverage() == 100 &&
              c2->getEnrollments()[0].getLetterGrade() == "YT", "Bonus dahil ortalama 100 ile sinirli");
        check(c2->getEnrollments()[1].getAverage() == 30 &&
              c2->getEnrollments()[1].getLetterGrade() == "YZ", "Girilmemis notlar sifir");

        dept.enroll(s2, 103);
        addAssessment(*c3, "A", 30, 100, 100);
        addAssessment(*c3, "B", 20, 100, 100);
        addAssessment(*c3, "C", 50, 100, 100);
        c3->startGrading();
        c3->enterScore(1002, 0, 89.996);
        c3->enterScore(1002, 1, 89.996);
        c3->enterScore(1002, 2, 89.996);
        c3->finalizeGrades();
        check(c3->getEnrollments()[0].getAverage() == 90 &&
              c3->getEnrollments()[0].getLetterGrade() == "AA", "Harf notu yuvarlanmis ortalamaya gore");

        dept.listCourses();
        // Not listesi başka bir ekrandaki sayı biçimini değiştirmemeli.
        auto oldFlags = std::cout.flags();
        auto oldPrecision = std::cout.precision();
        std::cout << std::hex << std::scientific;
        std::cout.precision(5);
        auto testFlags = std::cout.flags();
        c1->printGradeList();
        bool formatPreserved = std::cout.flags() == testFlags && std::cout.precision() == 5;
        std::cout.flags(oldFlags);
        std::cout.precision(oldPrecision);
        check(formatPreserved, "Not listesi onceki sayi bicimini korudu");

        // 0.5 sınırında manuel yuvarlama ve Enrollment not kontrolü.
        TestAssessment roundingAssessment("Yuvarlama", 1, 100, 1);
        std::vector<Assessment*> roundingAssessments;
        roundingAssessments.push_back(&roundingAssessment);
        Enrollment rounding(s1, 1);
        rounding.setScore(0, 1.125);
        check(rounding.calculateAverage(roundingAssessments) == 1.13,
              "Tam yarim yukari yuvarlandi");
        rounding.setScore(0, 1.12499999999);
        check(rounding.calculateAverage(roundingAssessments) == 1.12,
              "Yarimin alti asagi yuvarlandi");
        expectError("Enrollment negatif not", [&] { rounding.setScore(0, -1); });
        check(rounding.getScores()[0] == 1.12499999999 && rounding.getAverage() == 1.12,
              "Enrollment gecersiz notta degismedi");
        TestAssessment half("Yarim", 50, 100, 100);
        std::vector<Assessment*> halves(1, &half);
        Enrollment edge(s1, 1);
        edge.setScore(0, 79.99);
        check(edge.calculateAverage(halves) == 40.0, "39.995 degeri 40.00 olur");

        std::cout << "\nTum " << testsPassed << " kontrol BASARILI.\n";
        return 0;
    } catch (const std::string& e) {
        std::cerr << e << '\n';
        return 1;
    } catch (...) {
        std::cerr << "Beklenmedik hata.\n";
        return 1;
    }
}
