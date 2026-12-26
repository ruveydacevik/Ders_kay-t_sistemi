//Ogrenci: Selin Aslan
//Tarih: 25.12.2026

#ifndef EXAM_H
#define EXAM_H

#include "Assessment.h"

// 100 uzerinden notlandirilan sinav sinifi (alt sinir / baraj notu icerebilir)
class Exam : public Assessment {
private:
    double minScore; // Dersi gecmek icin gereken minimum sinav notu (baraj yoksa 0)

public:
    Exam(const std::string& name, double weight, double minScore = 0.0);
    ~Exam() override = default;

    double getMinScore() const;
    double getMaxScore() const override;
    double contribution(double score) const override;
    bool isPassing(double score) const override;
};

#endif