//Ogrenci: TUANA YAMAN
//Tarih: 27.12.2026

#include "Department.h"
#include "Course.h"
#include "Student.h"
#include "Instructor.h"
#include "UserFactory.h"
#include "Exam.h"
#include "Homework.h"
#include "Project.h"
#include "LetterGrading.h"
#include "PassFailGrading.h"
#include <iostream>
#include <limits>
#include <string>

// Tam sayi girisini dogrular; EOF durumunda -1 dondurur.
int readInt(const std::string& prompt) {
    int value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) return value;
        if (std::cin.eof()) return -1;
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Lutfen sayi giriniz.\n";
    }
}

// En az uc degerlendirme ekler. Parametreler ornek gecme ve agirlik
// kosullarini ders bazinda ayarlamayi saglar.
void addCourseWithAssessments(Department& department, int id,
                              const std::string& name, int credits,
                              Instructor* instructor, GradingPolicy* policy,
                              int capacity = 30, double minExamScore = 0.0,
                              double projectWeight = 50.0,
                              const std::string& examName = "Vize") {
    Course* course = new Course(id, name, credits, capacity, instructor, policy);
    course->addAssessment(new Exam(examName, 30.0, minExamScore));
    course->addAssessment(new Homework("Odev", 20.0, 10.0));
    course->addAssessment(new Project("Proje", projectWeight, 10.0));
    department.addCourse(course);
}

int main() {
    try {
        // Course nesneleri bu politikalari odunc kullanir. Politika nesneleri
        // Department ve onun sahip oldugu Course nesnelerinden uzun yasar.
        LetterGrading letterPolicy;
        PassFailGrading passFailPolicy;
        Department department("Bilgisayar Muhendisligi");
        UserFactory userFactory;

        // Kullanici nesnelerini tekillik denetimi yapan UserFactory olusturur.
        Instructor* instructor1 = userFactory.createInstructor(
            9001, "Ayse Yilmaz", "hoca1", "12345", "Dr.");
        Instructor* instructor2 = userFactory.createInstructor(
            9002, "Mehmet Demir", "hoca2", "12345", "Dr.");
        department.addUser(instructor1);
        department.addUser(instructor2);

        department.addUser(userFactory.createStudent(
            1001, "Ali Kaya", "ogrenci1", "12345", 6));
        department.addUser(userFactory.createStudent(
            1002, "Ayse Demir", "ogrenci2", "12345", 30));
        department.addUser(userFactory.createStudent(
            1003, "Ece Yilmaz", "ogrenci3", "12345", 30));
        department.addUser(userFactory.createStudent(
            1004, "Can Aydin", "ogrenci4", "12345", 30));
        department.addUser(userFactory.createStudent(
            1005, "Deniz Ak", "ogrenci5", "12345", 30));

        // 101 kapasitesi iki ogrencidir. Sinavdan en az 40 alma kosulu vardir.
        addCourseWithAssessments(department, 101, "Nesne Tabanli Programlama I",
                                 4, instructor1, &letterPolicy, 2, 40.0, 50.0,
                                 "Final Sinavi");
        addCourseWithAssessments(department, 102, "Matematik",
                                 3, instructor2, &passFailPolicy);
        addCourseWithAssessments(department, 103, "Fizik",
                                 3, instructor2, &letterPolicy);
        // Bu dersin baslangictaki agirlik toplami 90'dir.
        // Ogretim elemani 10 agirlikli degerlendirme ekleyerek 100 yapabilir.
        addCourseWithAssessments(department, 104, "Algoritma",
                                 4, instructor1, &passFailPolicy, 30, 0.0, 40.0);

        std::cout << "Ders Kayit ve Not Sistemi\n"
                  << "Ornek ogrenci girisi: ogrenci1 / 12345\n"
                  << "Ornek ogretim elemani girisi: hoca1 / 12345\n";

        while (true) {
            std::cout << "\n1. Giris yap\n2. Dersleri listele\n0. Cikis\n";
            int choice = readInt("Seciminiz: ");
            if (choice == 0 || choice < 0) break;
            if (choice == 2) {
                department.listCourses();
                continue;
            }
            if (choice != 1) {
                std::cout << "Gecersiz secim.\n";
                continue;
            }

            std::string username, password;
            std::cout << "Kullanici adi: ";
            std::cin >> username;
            if (std::cin.eof()) break;
            std::cout << "Sifre: ";
            std::cin >> password;
            if (std::cin.eof()) break;

            try {
                User* user = department.login(username, password);
                std::cout << "Hos geldiniz, " << user->getName()
                          << " (" << user->getRole() << ")\n";
                user->printProperties();
                // Polimorfizm dogru Student veya Instructor menusunu cagirir.
                user->showMenu(department);
            } catch (const std::string& error) {
                std::cout << "Giris veya islem basarisiz: " << error << '\n';
            } catch (const std::exception& error) {
                std::cout << "Beklenmeyen hata: " << error.what() << '\n';
            }
        }

        std::cout << "Program kapatiliyor.\n";
        return 0;
    } catch (const std::string& error) {
        std::cerr << "Baslatma hatasi: " << error << '\n';
        return 1;
    } catch (const std::exception& error) {
        std::cerr << "Beklenmeyen hata: " << error.what() << '\n';
        return 1;
    }
}
