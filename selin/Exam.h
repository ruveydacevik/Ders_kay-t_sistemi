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
    Exam(const std::string& name, double weight, double minScore = 0.0);// Kurucu; minScore araligi kontrol edilir
    ~Exam() override = default;// Varsayilan sanal yikici

    double getMinScore() const;// Baraj notunu dondurur
    double getMaxScore() const override;// Azami puan olarak 100.0 dondurur
    double contribution(double score) const override;// Agirlikli ortalamaya katkisi hesaplar
    bool isPassing(double score) const override;// Notun baraji gecip gecmedigini denetler
};

#endif