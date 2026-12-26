//Ogrenci: Selin Aslan
//Tarih: 25.12.2026

#include "Assessment.h"
#include <stdexcept>

Assessment::Assessment(const std::string& name, double weight)
    : name(name), weight(weight) {
    // Agirlik sifir veya negatif olamaz
    if (weight <= 0.0 || weight > 100.0) {
        throw std::invalid_argument("Degerlendirme agirligi 0 ile 100 arasinda (0 haric) olmalidir.");
    }
}

const std::string& Assessment::getName() const {
    return name;
}

double Assessment::getWeight() const {
    return weight;
}

void Assessment::validateScore(double score) const {
    double maxScore = getMaxScore();
    if (score < 0.0 || score > maxScore) {
        throw std::out_of_range("Gecersiz not: Not 0 ile " + std::to_string(maxScore) + " arasinda olmalidir.");
    }
}

bool Assessment::isPassing(double score) const {
    validateScore(score);
    return true;
}