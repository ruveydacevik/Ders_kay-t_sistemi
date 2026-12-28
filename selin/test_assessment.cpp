//Ogrenci: Selin Aslan
//Tarih: 25.12.2026

#include "Exam.h"
#include "Homework.h"
#include "Project.h"
#include <cassert>
#include <cmath>
#include <iostream>
#include <stdexcept>

// Kayan nokta (floating-point) karsilastirmalarinda hassasiyet farkini tolere eder.
bool nearlyEqual(double a, double b, double eps = 1e-6) {
    return std::fabs(a - b) < eps;
}

int main() {
    // 1. Polimorfik katki hesabi ve gecme/baraj senaryosu testi
    Exam midterm("Midterm", 30.0, 0.0);
    Homework hw("Homework 1", 20.0, 10.0);
    Exam finalExam("Final", 50.0, 40.0);

// Temel sinif isaretci dizisiyle farkli turetilmis sinifleri birlikte yonetir.
    Assessment* list[3] = { &midterm, &hw, &finalExam };

    double total = list[0]->contribution(70.0) +
                   list[1]->contribution(8.0) +
                   list[2]->contribution(60.0);
    assert(nearlyEqual(total, 67.0)); // 21 + 16 + 30 = 67.00

    assert(finalExam.isPassing(60.0) == true); // Baraj ustu
    assert(finalExam.isPassing(35.0) == false); // Baraj alti kalma durumu
    assert(hw.isPassing(0.0) == true);          // Varsayilan isPassing true

  // 2. Project sinifi ve bonus puan katkisi testi
    Project project("Term Project", 25.0, 10.0);
    assert(nearlyEqual(project.getMaxScore(), 110.0));// 100 + 10 bonus
    assert(nearlyEqual(project.contribution(108.0), 27.0)); // 25 * 108 / 100

    // 3. Gecersiz not ve kurucu parametreleri icin istisna (exception) testleri
    bool caught = false;
    try {
        hw.validateScore(11.0); // maxScore 10 oldugu icin hata vermeli
    } catch (const std::out_of_range&) {
        caught = true;
    }
    assert(caught);

    caught = false;
    try {
        project.validateScore(115.0); // 100 + 10 bonus = 110 ustu hata vermeli
    } catch (const std::out_of_range&) {
        caught = true;
    }
    assert(caught);

    caught = false;
    try {
        Exam invalidExam("Bad Exam", -10.0, 0.0); // Negatif agirlik kurucuda reddedilmeli
        (void)invalidExam;// Kullanilmayan degisken uyarisini engeller
    } catch (const std::invalid_argument&) {
        caught = true;
    }
    assert(caught);

    std::cout << "Tum degerlendirme (Assessment) testleri basarili.\n";
    return 0;
}