//Ogrenci: Selin Aslan
//Tarih: 25.12.2026

#include "Project.h"
#include <stdexcept>

Project::Project(const std::string& name, double weight, double bonusLimit)
    : Assessment(name, weight), bonusLimit(bonusLimit) {
    if (bonusLimit < 0.0) {
        throw std::invalid_argument("Bonus siniri negatif olamaz.");
    }
}

double Project::getBonusLimit() const {
    return bonusLimit;
}

double Project::getMaxScore() const {
    return 100.0 + bonusLimit;
}

double Project::contribution(double score) const {
    validateScore(score);
    return (weight * score) / 100.0;
}