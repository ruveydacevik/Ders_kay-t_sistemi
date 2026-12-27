// Neval Yılmaz | Tarih: 26.12.2026
#include "Enrollment.h"
#include "Assessment.h"

// Yeni ogrenci kayit nesnesi olusturma.
Enrollment::Enrollment(Student* student, std::vector<double>::size_type assessmentCount)
    : student(student), scores(assessmentCount, 0.0),
      average(0.0), letterGrade("-") {
    if (student == nullptr)
        throw std::string("Ogrenci bos olamaz.");
}

Student* Enrollment::getStudent() const { return student; }

const std::vector<double>& Enrollment::getScores() const { return scores; }

double Enrollment::getAverage() const { return average; }

const std::string& Enrollment::getLetterGrade() const { return letterGrade; }

void Enrollment::appendScore() {
    scores.push_back(0.0);
}

// Belirtilrn indeksteki notu degistirir.
void Enrollment::setScore(int index, double score) {
    if (index < 0 || index >= static_cast<int>(scores.size()))
        throw std::string("Gecersiz degerlendirme indeksi.");
    if (score < 0.0)
        throw std::string("Gecersiz not.");
    scores[index] = score;
}

// Ogrencinin agirlikli ortalamasini hesaplar.
double Enrollment::calculateAverage(const std::vector<Assessment*>& assessments) {
    if (assessments.size() != scores.size())
        throw std::string("Not ve degerlendirme sayilari uyusmuyor.");

    double sum = 0.0;
    for (std::vector<double>::size_type i = 0; i < scores.size(); ++i)
        sum += assessments[i]->contribution(scores[i]);
    if (sum > 100.0)
        sum = 100.0;

    int rounded = static_cast<int>(sum * 100.0 + 0.5 + 1e-10);

    average = rounded / 100.0;
    return average;
}

void Enrollment::setLetterGrade(const std::string& g) {
    letterGrade = g;
}
