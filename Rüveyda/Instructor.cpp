// Ogrenci: Ruveyda Cevik
// Tarih: 27.12.2026

#include "Instructor.h"
#include "Menu.h"
#include "Department.h"
#include "Course.h"
#include "Assessment.h"
#include "Exam.h"
#include "Homework.h"
#include "Project.h"
#include "LetterGrading.h"
#include "PassFailGrading.h"
#include <iomanip>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

//namespace: yardimci fonksiyonlarin diger .cpp dosyalarıyla karismasini önler.
namespace {
// Sayisal olmayan girislerde akisi temizleyip gecerli tam sayi okur; EOF'ta -1 dondurur.
int readInstructorInt(const std::string& prompt) {
    int value;
    while (true) {
        std::cout << prompt; //Kullaniciya istenen degeri gösterir.
        if (std::cin >> value) return value; //gecerli sayi okunduysa döndürür.
        if (std::cin.eof()) return -1; //EOF gelirse cikar.
        std::cin.clear(); //Giris hatasini temizler.
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Satir sonuna kadar cop veriyi atar.
        std::cout << "Lutfen sayi giriniz.\n";
    }
}

// Sayisal olmayan girislerde akisi temizleyip gecerli ondalikli sayi okur.
double readInstructorDouble(const std::string& prompt) {
    double value;
    while (true) {
        std::cout << prompt; // Kullaniciya ondalikli girdi uyarisi verir.
        if (std::cin >> value) return value; // Gecerli double okunduysa dondurur.
        if (std::cin.eof()) return -1.0;
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Hatali satiri temizle.
        std::cout << "Lutfen sayi giriniz.\n";
    }
}

// Dersin varligini ve oturum acan ogretim elemanina ait oldugunu dogrular.
Course* requireOwnedCourse(Department& dept, int instructorID, int courseID) {
    Course* course = dept.findCourse(courseID); // Bolumde ID ile dersi ara.
    if (!course) {
        throw std::string("Ders bulunamadi.");// Ders yoksa menude yakalanacak hata firlat.
    }
    // Dersin hocasi yoksa veya ID mevcut ogretim elemanıyla eslesmiyorsa yetkisiz islem sayar.
    if (!course->getInstructor() ||
        course->getInstructor()->getID() != instructorID) {
        throw std::string("Bu ders size ait degil.");
    }
    return course; // Yetki dogrulanir, ders isaretcisini dondurur.
}
} 

// Temel User sinifini baslatir ve akademik unvan bilgisini saklar.
Instructor::Instructor(int userID, const std::string& name,
                       const std::string& username, const std::string& password,
                       const std::string& title)
    : User(userID, name, username, password), title(title) {}

Instructor::~Instructor() {}

std::string Instructor::getTitle() const {
    return title;
}

std::string Instructor::getRole() const {
    return "Instructor";
}

void Instructor::showMenu(Department& dept) {
    // Course nesneleri politika isaretcilerini odunc aldigi icin omru menu disinda da korunur.
    static LetterGrading letterPolicy;
    static PassFailGrading passFailPolicy;

    Menu menu("OGRETIM ELEMANI MENUSU");

    // 1. Yalnizca bu ogretim elemanina atanmis dersleri listeler.
    menu.addItem(1, "Derslerimi goster", [&dept, this]() {
        try {
            bool found = false;
            for (Course* course : dept.getCourses()) {
                if (course && course->getInstructor() &&
                    course->getInstructor()->getID() == getID()) {
                    course->printProperties();
                    found = true;
                }
            }
            if (!found) {
                std::cout << "Size atanmis ders bulunmuyor.\n";
            }
        } catch (const std::string& error) {
            std::cout << "Islem yapilamadi: " << error << '\n';
        } catch (const std::exception& error) {
            std::cout << "Islem yapilamadi: " << error.what() << '\n';
        }
    });

    // 2. Yetki kontrolu sonrasinda derse Exam, Homework veya Project degerlendirmesi ekler.
    menu.addItem(2, "Degerlendirme ekle", [&dept, this]() {
        try {
            int courseID = readInstructorInt("Ders kimligi: ");
            if (courseID < 0) return; // EOF geldiyse islemi sessizce sonlandirir.
            Course* course = requireOwnedCourse(dept, getID(), courseID);// Yetki kontrolu.

            std::cout << "1. Sinav (Exam)\n2. Odev (Homework)\n3. Proje (Project)\n";
            int type = readInstructorInt("Tur: ");
            std::string name;
            std::cout << "Degerlendirme adi: ";
            std::cin >> name;
            double weight = readInstructorDouble("Agirlik: ");

            // Secilen ture gore dinamik degerlendirme nesnesi olusturup derse baglar.
            if (type == 1) {
                course->addAssessment(new Exam(name, weight));
            } else if (type == 2) {
                double maxScore = readInstructorDouble("Maksimum puan: ");
                course->addAssessment(new Homework(name, weight, maxScore));
            } else if (type == 3) {
                double maxScore = readInstructorDouble("Maksimum puan: ");
                course->addAssessment(new Project(name, weight, maxScore));
            } else {
                std::cout << "Gecersiz degerlendirme turu.\n";
                return;
            }
            std::cout << "Degerlendirme eklendi.\n";
        } catch (const std::string& error) {
            std::cout << "Islem yapilamadi: " << error << '\n';
        } catch (const std::exception& error) {
            std::cout << "Islem yapilamadi: " << error.what() << '\n';
        }
    });

    // 3. Kendi dersinin notlandirma politikasini Harf veya Yeterli/Yetersiz olarak degistirir.
    menu.addItem(3, "Notlandirma politikasini degistir", [&dept, this]() {
        try {
            int courseID = readInstructorInt("Ders kimligi: ");
            if (courseID < 0) return;
            Course* course = requireOwnedCourse(dept, getID(), courseID);

            std::cout << "1. Harf notu\n2. Yeterli/Yetersiz\n";
            int policyChoice = readInstructorInt("Politika: ");
            if (policyChoice == 1) {
                course->setPolicy(&letterPolicy);// Harf notu politikasini bagla.
                std::cout << "Harf notu politikasi secildi.\n";
            } else if (policyChoice == 2) {
                course->setPolicy(&passFailPolicy);
                std::cout << "Yeterli/Yetersiz politikasi secildi.\n";
            } else {
                std::cout << "Gecersiz politika secimi.\n";
            }
        } catch (const std::string& error) {
            std::cout << "Islem yapilamadi: " << error << '\n';
        } catch (const std::exception& error) {
            std::cout << "Islem yapilamadi: " << error.what() << '\n';
        }
    });

    // 4. Yetki kontrolu sonrasinda ders icin not giris asamasini baslatir.
    menu.addItem(4, "Not girisini baslat", [&dept, this]() {
        try {
            int courseID = readInstructorInt("Ders kimligi: ");
            if (courseID < 0) return;
            Course* course = requireOwnedCourse(dept, getID(), courseID);
            course->startGrading();// Ders durumunu not girisine gecirir.
            std::cout << "Not girisi baslatildi.\n";
        } catch (const std::string& error) {
            std::cout << "Islem yapilamadi: " << error << '\n';
        } catch (const std::exception& error) {
            std::cout << "Islem yapilamadi: " << error.what() << '\n';
        }
    });

    // 5. Degerlendirme listesini gosterip secilen ogrenciye iki ondalik hassasiyetle not girer.
    menu.addItem(5, "Not gir", [&dept, this]() {
        try {
            int courseID = readInstructorInt("Ders kimligi: ");
            if (courseID < 0) return;
            Course* course = requireOwnedCourse(dept, getID(), courseID);

            // Kullanicinin dogru indeksi secmesi icin mevcut degerlendirmeleri listeler.
            const std::vector<Assessment*>& assessments = course->getAssessments();
            std::cout << "Degerlendirmeler:\n";
            for (std::size_t i = 0; i < assessments.size(); ++i) {
                std::cout << i << ". " << assessments[i]->getName() << '\n';
            }

            int studentID = readInstructorInt("Ogrenci numarasi: ");
            int index = readInstructorInt("Degerlendirme indeksi: ");
            double score = readInstructorDouble("Not: ");

            std::cout << std::fixed << std::setprecision(2); // Ciktiyi 2 ondalik basamaga sabitler.
            course->enterScore(studentID, index, score);// Notu ilgili kayda isler.
            std::cout << "Not kaydedildi.\n";
        } catch (const std::string& error) {
            std::cout << "Islem yapilamadi: " << error << '\n';
        } catch (const std::exception& error) {
            std::cout << "Islem yapilamadi: " << error.what() << '\n';
        }
    });

    // 6. Kendi dersindeki notlari hesaplayip kesinlestirir.
    menu.addItem(6, "Notlari kesinlestir", [&dept, this]() {
        try {
            int courseID = readInstructorInt("Ders kimligi: ");
            if (courseID < 0) return;
            Course* course = requireOwnedCourse(dept, getID(), courseID);
            course->finalizeGrades(); // Ortalamalari ve nihai notlari kesinlestirir.
            std::cout << "Notlar kesinlestirildi.\n";
        } catch (const std::string& error) {
            std::cout << "Islem yapilamadi: " << error << '\n';
        } catch (const std::exception& error) {
            std::cout << "Islem yapilamadi: " << error.what() << '\n';
        }
    });

    // 7. Kendi dersinin not listesini iki ondalik basamak biciminde yazdirir.
    menu.addItem(7, "Not listesini goster", [&dept, this]() {
        try {
            int courseID = readInstructorInt("Ders kimligi: ");
            if (courseID < 0) return;
            Course* course = requireOwnedCourse(dept, getID(), courseID);
            std::cout << std::fixed << std::setprecision(2); // Tablo/not ciktisi 2 ondalik basamak.
            course->printGradeList();
        } catch (const std::string& error) {
            std::cout << "Islem yapilamadi: " << error << '\n';
        } catch (const std::exception& error) {
            std::cout << "Islem yapilamadi: " << error.what() << '\n';
        }
    });

    // 8. Cikis bayragi (true) ile ogretim elemani menusunden cikar.
    menu.addItem(8, "Oturumu kapat", []() {
        std::cout << "Oturum kapatiliyor...\n";
    }, true);

    menu.run();// Menu dongusunu baslatir.
}

// Once temel User bilgilerini, ardindan akademik unvani yazdirir.
void Instructor::printProperties() const {
    User::printProperties();
    std::cout << "Akademik unvan: " << title << '\n';
}