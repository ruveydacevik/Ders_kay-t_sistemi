//Ogrenci: TUANA YAMAN
//Tarih: 27.12.2026

#include "PassFailGrading.h"

std::string PassFailGrading::letterFor(double average, bool passed) const {
    // Iki kosul da gereklidir: ortalama en az 60 olmali ve passed true olmali.
    if (average >= 60.0 && passed) {
        return "YT";
    }

    return "YZ";
}
