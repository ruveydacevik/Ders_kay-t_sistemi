//Ogrenci: TUANA YAMAN
//Tarih: 27.12.2026

#include "LetterGrading.h"
#include "PassFailGrading.h"
#include <iostream>
#include <string>

// Bir sonucu beklenen degerle karsilastirip test sonucunu ekrana yazar.
bool checkResult(const std::string& testName,
                 const std::string& actual,
                 const std::string& expected) {
    if (actual == expected) {
        std::cout << "[BASARILI] " << testName << " -> " << actual << '\n';
        return true;
    }

    std::cout << "[HATALI] " << testName
              << ": beklenen " << expected << ", gelen " << actual << '\n';
    return false;
}

int main() {
    LetterGrading letterPolicy;
    PassFailGrading passFailPolicy;
    int failedTests = 0;

    // Harf tablosunun sinir degerlerini ve FF kosulunu kontrol et.
    failedTests += !checkResult("90 puan AA", letterPolicy.letterFor(90.0, true), "AA");
    failedTests += !checkResult("85 puan BA", letterPolicy.letterFor(85.0, true), "BA");
    failedTests += !checkResult("67 puan DC", letterPolicy.letterFor(67.0, true), "DC");
    failedTests += !checkResult("50 puan FD", letterPolicy.letterFor(50.0, true), "FD");
    failedTests += !checkResult("49.99 puan FF", letterPolicy.letterFor(49.99, true), "FF");
    failedTests += !checkResult("Gecme kosulu yoksa FF", letterPolicy.letterFor(95.0, false), "FF");

    // Yeterli/yetersiz yonteminde ortalama ve gecme kosulunu birlikte kontrol et.
    failedTests += !checkResult("60 puan ve kosul saglandi YT",
                                passFailPolicy.letterFor(60.0, true), "YT");
    failedTests += !checkResult("60 alti YZ",
                                passFailPolicy.letterFor(59.99, true), "YZ");
    failedTests += !checkResult("Gecme kosulu yoksa YZ",
                                passFailPolicy.letterFor(90.0, false), "YZ");

    if (failedTests == 0) {
        std::cout << "Tum notlandirma testleri basarili.\n";
        return 0;
    }

    std::cout << failedTests << " test basarisiz.\n";
    return 1;
}
