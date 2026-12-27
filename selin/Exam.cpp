//Ogrenci: Selin Aslan
//Tarih: 25.12.2026

#include "Exam.h"
#include <stdexcept>

// Sinav nesnesini kurar; taban sinifi baslatir ve gecme esigini [0, 100] araliginda denetler.
Exam::Exam(const std::string& name, double weight, double minScore)
    : Assessment(name, weight), minScore(minScore) {
    if (minScore < 0.0 || minScore > 100.0) {
        throw std::invalid_argument("Minimum gecme notu 0 ile 100 arasinda olmalidir.");
    }
}

double Exam::getMinScore() const {
    return minScore;// Tanımlı minimum gecme puanini dondurur
}


double Exam::getMaxScore() const {
    return 100.0;// Sinavlar 100'luk sistemde degerlendirilir
}

// Notu dogruladiktan sonra genel ortalamaya yuzdelik katkisi hesaplar.
double Exam::contribution(double score) const {
    validateScore(score);
    return (weight * score) / 100.0;
}

// Gecerli bir not icin sinavin gecme esigini karsilayip karsilamadigini kontrol eder.
bool Exam::isPassing(double score) const {
    validateScore(score);
    return score >= minScore;
}