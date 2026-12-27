//Ogrenci: TUANA YAMAN
//Tarih: 27.12.2026

#ifndef PASS_FAIL_GRADING_H
#define PASS_FAIL_GRADING_H

#include "GradingPolicy.h"

// Harf notu yerine yeterli/yetersiz sonucu veren notlandirma yontemi.
class PassFailGrading : public GradingPolicy {
public:
    // Ortalama en az 60 ve diger gecme kosullari saglanirsa YT dondurur.
    std::string letterFor(double average, bool passed) const override;
};

#endif
