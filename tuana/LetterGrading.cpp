//Ogrenci: TUANA YAMAN
//Tarih: 27.12.2026

#include "LetterGrading.h"

std::string LetterGrading::letterFor(double average, bool passed) const {
    // Sinav gibi bir bilesenin gecme kosulu saglanmadiysa genel harf FF olur.
    if (!passed) {
        return "FF";
    }

    // Araliklari yuksek nottan dusuge kontrol etmek sinir degerleri dogru siniflar.
    if (average >= 90.0) return "AA";
    if (average >= 85.0) return "BA";
    if (average >= 80.0) return "BB";
    if (average >= 75.0) return "CB";
    if (average >= 70.0) return "CC";
    if (average >= 65.0) return "DC";
    if (average >= 60.0) return "DD";
    if (average >= 50.0) return "FD";

    return "FF";
}
