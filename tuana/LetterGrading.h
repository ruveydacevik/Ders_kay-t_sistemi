//Ogrenci: TUANA YAMAN
//Tarih: 27.12.2026

#ifndef LETTER_GRADING_H
#define LETTER_GRADING_H

#include "GradingPolicy.h"

// Ortalama puanini harf notuna ceviren notlandirma yontemi.
class LetterGrading : public GradingPolicy {
public:
    // Gecme kosulu saglanmadiysa FF, aksi durumda tabloya gore harf dondurur.
    std::string letterFor(double average, bool passed) const override;
};

#endif
