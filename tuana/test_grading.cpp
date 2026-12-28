//Ogrenci: TUANA YAMAN
//Tarih: 27.12.2026

#include "LetterGrading.h"
#include "PassFailGrading.h"
#include <cassert>
#include <iostream>

int main() {
    LetterGrading letterPolicy;
    PassFailGrading passFailPolicy;

    // Harf notu tablosundaki sinir degerlerini kontrol eder.
    assert(letterPolicy.letterFor(90.0, true) == "AA");
    assert(letterPolicy.letterFor(85.0, true) == "BA");
    assert(letterPolicy.letterFor(67.0, true) == "DC");
    assert(letterPolicy.letterFor(50.0, true) == "FD");
    assert(letterPolicy.letterFor(49.99, true) == "FF");

    // Bir degerlendirme gecme kosulu saglanmadiysa harf notu FF olmalidir.
    assert(letterPolicy.letterFor(95.0, false) == "FF");

    // Yeterli/Yetersiz politikasinin ortalama ve gecme kosulu kontrolleri.
    assert(passFailPolicy.letterFor(60.0, true) == "YT");
    assert(passFailPolicy.letterFor(59.99, true) == "YZ");
    assert(passFailPolicy.letterFor(90.0, false) == "YZ");

    std::cout << "Tum notlandirma testleri basarili.\n";
    return 0;
}
