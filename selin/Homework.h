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
    Homework(const std::string& name, double weight, double maxScore = 10.0);
    ~Homework() override = default;

    double getMaxScore() const override;
    double contribution(double score) const override;
};

#endif