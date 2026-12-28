//Ogrenci: TUANA YAMAN
//Tarih: 27.12.2026

#ifndef GRADING_POLICY_H
#define GRADING_POLICY_H

#include <string>

// Tum notlandirma yontemleri icin ortak soyut temel sinif.
class GradingPolicy {
public:
    // Alt sinif nesnelerinin temel sinif isaretcisiyle guvenli silinmesini saglar.
    virtual ~GradingPolicy();

    // Ortalama ve gecme kosuluna gore sonuc metni dondurur.
    virtual std::string letterFor(double average, bool passed) const = 0;
};

#endif
