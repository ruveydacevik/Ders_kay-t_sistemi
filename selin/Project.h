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
    Project(const std::string& name, double weight, double bonusLimit = 0.0);
    ~Project() override = default;

    double getBonusLimit() const;
    double getMaxScore() const override;
    double contribution(double score) const override;
};

#endif