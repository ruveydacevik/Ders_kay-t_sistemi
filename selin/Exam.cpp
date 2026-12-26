//Ogrenci: Selin Aslan
//Tarih: 25.12.2026

#include "Exam.h"
#include <stdexcept>

Exam::Exam(const std::string& name, double weight, double minScore)
    : Assessment(name, weight), minScore(minScore) {
    if (minScore < 0.0 || minScore > 100.0) {
        throw std::invalid_argument("Minimum gecme notu 0 ile 100 arasinda olmalidir.");
    }
}

double Exam::getMinScore() const {
    return minScore;
}

double Exam::getMaxScore() const {
    return 100.0;
}

double Exam::contribution(double score) const {
    validateScore(score);
    return (weight * score) / 100.0;
}

bool Exam::isPassing(double score) const {
    validateScore(score);
    return score >= minScore;
}