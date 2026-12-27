//Ogrenci: TUANA YAMAN
//Tarih: 27.12.2026

#include "Department.h"
#include "Course.h"
#include "Student.h"
#include "Instructor.h"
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

// Ondalikli not girisini dogrular.
double readDouble(const std::string& prompt) {
    double value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) return value;
        if (std::cin.eof()) return -1.0;
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Lutfen sayi giriniz.\n";
    }
}

// Baslangicta gereken ornek dersleri ve uc degerlendirme turunu kurar.
void addCourseWithAssessments(Department& department, int id,
                              const std::string& name, int credits,
                              Instructor* instructor, GradingPolicy* policy) {
    Course* course = new Course(id, name, credits, 30, instructor, policy);
    course->addAssessment(new Exam("Vize", 30.0));
    course->addAssessment(new Homework("Odev", 20.0, 10.0));
    course->addAssessment(new Project("Final Projesi", 50.0, 10.0));
    department.addCourse(course);
}

// Ogrencinin kendi kayitlarini ve kesinlesen notlarini gosterir.
void showStudentCourses(const Department& department, const Student& student) {
    bool found = false;
    for (Course* course : department.getCourses()) {
        for (const Enrollment& enrollment : course->getEnrollments()) {
            if (enrollment.getStudent()->getID() == student.getID()) {
                found = true;
                std::cout << course->getID() << " - " << course->getName()
                          << " (" << course->getStatusName() << ")";
                if (course->getStatus() == CourseStatus::Finalized) {
                    std::cout << " | Ortalama: " << enrollment.getAverage()
                              << " | Sonuc: " << enrollment.getLetterGrade();
                }
                std::cout << '\n';
            }
        }
    }
    if (!found) std::cout << "Henuz bir derse kayitli degilsiniz.\n";
}

// Ogretim elemaninin sadece kendi dersine islem yapmasini saglar.
Course* findInstructorCourse(Department& department,
                             const Instructor& instructor, int courseID) {
    Course* course = department.findCourse(courseID);
    if (course->getInstructor()->getID() != instructor.getID()) {
        throw std::string("Bu ders size ait degil.");
    }
    return course;
}

// Ogrenci icin ders kaydi, ders birakma ve not goruntuleme secenekleri.
void runStudentMenu(Department& department, Student& student) {
    while (true) {
        std::cout << "\nOgrenci Menusu - " << student.getName() << '\n'
                  << "1. Dersleri listele\n"
                  << "2. Derse kaydol\n"
                  << "3. Dersi birak\n"
                  << "4. Derslerimi ve notlarimi goster\n"
                  << "0. Oturumu kapat\n";
        int choice = readInt("Seciminiz: ");
        if (choice == 0 || choice < 0) return;

        try {
            if (choice == 1) {
                department.listCourses();
            } else if (choice == 2) {
                int courseID = readInt("Ders kimligi: ");
                department.enroll(&student, courseID);
                std::cout << "Derse kayit basarili.\n";
            } else if (choice == 3) {
                int courseID = readInt("Birakilacak ders kimligi: ");
                department.drop(student.getID(), courseID);
                std::cout << "Ders kaydi silindi.\n";
            } else if (choice == 4) {
                showStudentCourses(department, student);
            } else {
                std::cout << "Gecersiz secim.\n";
            }
        } catch (const std::string& error) {
            std::cout << "Islem yapilamadi: " << error << '\n';
        } catch (const std::exception& error) {
            std::cout << "Islem yapilamadi: " << error.what() << '\n';
        }
    }
}

// Ogretim elemani kendi derslerinde notlandirma asamalarini yurutur.
void runInstructorMenu(Department& department, Instructor& instructor,
                       LetterGrading& letterPolicy,
                       PassFailGrading& passFailPolicy) {
    while (true) {
        std::cout << "\nOgretim Elemani Menusu - " << instructor.getName() << '\n'
                  << "1. Derslerimi goster\n"
                  << "2. Bir ders icin not girisini baslat\n"
                  << "3. Ogrenci notu gir\n"
                  << "4. Notlari kesinlestir\n"
                  << "5. Not listesini goster\n"
                  << "6. Notlandirma politikasini degistir\n"
                  << "0. Oturumu kapat\n";
        int choice = readInt("Seciminiz: ");
        if (choice == 0 || choice < 0) return;

        try {
            if (choice == 1) {
                bool found = false;
                for (Course* course : department.getCourses()) {
                    if (course->getInstructor()->getID() == instructor.getID()) {
                        course->printProperties();
                        found = true;
                    }
                }
                if (!found) std::cout << "Size atanmis ders bulunmuyor.\n";
            } else if (choice == 2) {
                int id = readInt("Ders kimligi: ");
                findInstructorCourse(department, instructor, id)->startGrading();
                std::cout << "Not girisi baslatildi.\n";
            } else if (choice == 3) {
                int id = readInt("Ders kimligi: ");
                Course* course = findInstructorCourse(department, instructor, id);
                std::cout << "Degerlendirmeler\n";
                const std::vector<Assessment*>& assessments = course->getAssessments();
                for (std::size_t i = 0; i < assessments.size(); ++i)
                    std::cout << i << ". " << assessments[i]->getName() << '\n';
                int studentID = readInt("Ogrenci numarasi: ");
                int index = readInt("Degerlendirme indeksi: ");
                double score = readDouble("Not: ");
                course->enterScore(studentID, index, score);
                std::cout << "Not kaydedildi.\n";
            } else if (choice == 4) {
                int id = readInt("Ders kimligi: ");
                findInstructorCourse(department, instructor, id)->finalizeGrades();
                std::cout << "Notlar kesinlestirildi.\n";
            } else if (choice == 5) {
                int id = readInt("Ders kimligi: ");
                findInstructorCourse(department, instructor, id)->printGradeList();
            } else if (choice == 6) {
                int id = readInt("Ders kimligi: ");
                Course* course = findInstructorCourse(department, instructor, id);
                std::cout << "1. Harf notu\n2. Yeterli/Yetersiz\n";
                int policyChoice = readInt("Politika: ");
                if (policyChoice == 1) {
                    course->setPolicy(&letterPolicy);
                    std::cout << "Harf notu politikasi secildi.\n";
                } else if (policyChoice == 2) {
                    course->setPolicy(&passFailPolicy);
                    std::cout << "Yeterli/Yetersiz politikasi secildi.\n";
                } else {
                    std::cout << "Gecersiz politika secimi.\n";
                }
            } else {
                std::cout << "Gecersiz secim.\n";
            }
        } catch (const std::string& error) {
            std::cout << "Islem yapilamadi: " << error << '\n';
        } catch (const std::exception& error) {
            std::cout << "Islem yapilamadi: " << error.what() << '\n';
        }
    }
}

int main() {
    try {
        // Politikalar Department'tan once olusturulur; Course bunlari odunc kullanir.
        LetterGrading letterPolicy;
        PassFailGrading passFailPolicy;
        Department department("Bilgisayar Muhendisligi");

        Instructor* instructor1 = new Instructor(
            9001, "Ayse Yilmaz", "hoca1", "12345", "Dr.");
        Instructor* instructor2 = new Instructor(
            9002, "Mehmet Demir", "hoca2", "12345", "Dr.");
        department.addUser(instructor1);
        department.addUser(instructor2);

        department.addUser(new Student(1001, "Ali Kaya", "ogrenci1", "12345"));
        department.addUser(new Student(1002, "Ayse Demir", "ogrenci2", "12345"));
        department.addUser(new Student(1003, "Ece Yilmaz", "ogrenci3", "12345"));
        department.addUser(new Student(1004, "Can Aydin", "ogrenci4", "12345"));
        department.addUser(new Student(1005, "Deniz Ak", "ogrenci5", "12345"));

        addCourseWithAssessments(department, 101, "Nesne Tabanli Programlama I",
                                 4, instructor1, &letterPolicy);
        addCourseWithAssessments(department, 102, "Matematik",
                                 3, instructor2, &passFailPolicy);
        addCourseWithAssessments(department, 103, "Fizik",
                                 3, instructor2, &letterPolicy);
        addCourseWithAssessments(department, 104, "Algoritma",
                                 4, instructor1, &passFailPolicy);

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
                if (Student* student = dynamic_cast<Student*>(user)) {
                    runStudentMenu(department, *student);
                } else if (Instructor* instructor = dynamic_cast<Instructor*>(user)) {
                    runInstructorMenu(department, *instructor,
                                      letterPolicy, passFailPolicy);
                }
            } catch (const std::string& error) {
                std::cout << "Giris basarisiz: " << error << '\n';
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
