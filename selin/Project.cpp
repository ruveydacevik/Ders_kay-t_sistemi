//Ogrenci: Selin Aslan
//Tarih: 25.12.2026

#include "Project.h"
#include <stdexcept>

// Proje nesnesini kurar; taban sinifi baslatir ve bonus sinirinin negatif olmadigini denetler.
Project::Project(const std::string& name, double weight, double bonusLimit)
    : Assessment(name, weight), bonusLimit(bonusLimit) {
    if (bonusLimit < 0.0) {
        throw std::invalid_argument("Bonus siniri negatif olamaz.");
    }
}

double Project::getBonusLimit() const {
    return bonusLimit;// Tanimlanan bonus puan ust sinirini dondurur
}

double Project::getMaxScore() const {
    return 100.0 + bonusLimit;// Temel 100 puan ile bonus sinirinin toplami
}
// Notu dogruladiktan sonra projenin ortalamaya yuzdelik katkisi hesaplar (bonus dahil puan 100'e oranlanir).
double Project::contribution(double score) const {
    validateScore(score);
    return (weight * score) / 100.0;
}