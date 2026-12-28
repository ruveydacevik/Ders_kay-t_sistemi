//Ogrenci: Selin Aslan
//Tarih: 25.12.2026

#ifndef ASSESSMENT_H
#define ASSESSMENT_H

#include <string>

// Dersin notlandirilan tum bilesenleri (Sinav, Odev, Proje) icin abstract base class
class Assessment {
protected:
    std::string name;   // Degerlendirmenin adi (ornek: Midterm)
    double weight;      // Ortalamadaki yuzde agirligi (0'dan buyuk olmali)

public:
    Assessment(const std::string& name, double weight);
    virtual ~Assessment() {} // Abstract base class icin virtual destructor

    const std::string& getName() const;
    double getWeight() const;

    // Alt siniflarin kendine ozgu olarak dolduracagi pure virtual fonksiyonlar
    virtual double getMaxScore() const = 0;
    virtual double contribution(double score) const = 0;

    // Notun 0 ile getMaxScore() araliginda olup olmadigini dogrular
    virtual void validateScore(double score) const;

    // Degerlendirme icin asgari gecme kosulu (varsayilan olarak true)
    virtual bool isPassing(double score) const;
};

#endif