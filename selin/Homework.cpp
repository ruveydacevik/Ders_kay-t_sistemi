//Ogrenci: Selin Aslan
//Tarih: 25.12.2026

#include "Homework.h"
#include <stdexcept>

// Odev nesnesini kurar; taban sinifi baslatir ve azami puanin pozitif oldugunu denetler.
Homework::Homework(const std::string& name, double weight, double maxScore)
    : Assessment(name, weight), maxScore(maxScore) {
    if (maxScore <= 0.0) {
        throw std::invalid_argument("Odevin maksimum notu 0'dan buyuk olmalidir.");
    }
}

double Homework::getMaxScore() const {
    return maxScore;// Odevin en yuksek puanini dondurur
}
// Notu dogruladiktan sonra odevin genel ortalamaya katkisi hesaplar.
double Homework::contribution(double score) const {
    validateScore(score);
    return (weight * score) / maxScore;
}