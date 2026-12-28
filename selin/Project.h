//Ogrenci: Selin Aslan
//Tarih: 25.12.2026

#ifndef PROJECT_H
#define PROJECT_H

#include "Assessment.h"

// 100 uzerinden notlandirilan ve ek puan (bonus) icerebilen proje sinifi
class Project : public Assessment {
private:
    double bonusLimit; // Ekstra ozellikler icin verilebilecek en fazla ek puan (ornek: 10.0)

public:
    Project(const std::string& name, double weight, double bonusLimit = 0.0);// Kurucu; bonusLimit >= 0 olmalidir
    ~Project() override = default;// Varsayilan sanal yikici

    double getBonusLimit() const;// Bonus sinirini dondurur
    double getMaxScore() const override;// Azami puan olarak (100.0 + bonusLimit) dondurur
    double contribution(double score) const override;// Notu dogrulayip ortalamaya katkisi hesaplar
};

#endif