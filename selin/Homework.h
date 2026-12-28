//Ogrenci: Selin Aslan
//Tarih: 25.12.2026

#ifndef HOMEWORK_H
#define HOMEWORK_H

#include "Assessment.h"

// Belirlenen maxScore uzerinden notlandirilan odev sinifi
class Homework : public Assessment {
private:
    double maxScore; // Odevin tam puani (ornek: 10.0)

public:
    Homework(const std::string& name, double weight, double maxScore = 10.0);// Kurucu; maxScore > 0 olmalidir
    ~Homework() override = default;// Varsayilan sanal yikici

    double getMaxScore() const override;// Odevin maksimum puanini dondurur
    double contribution(double score) const override;// Agirlikli ortalamaya katkisi hesaplar
};

#endif