//Ogrenci: Selin Aslan
//Tarih: 25.12.2026

#include "Assessment.h"// Sinif bildirimi ve sanal arayuz (getMaxScore vb.) icin
#include <stdexcept>

// Assessment kurucusu: Degerlendirme adini ve toplam not icindeki agirligini baslatir.
// Gecersiz agirliklar (0 ve altinda veya 100'un uzerinde) nesne olusumunu engeller.
Assessment::Assessment(const std::string& name, double weight)
    : name(name), weight(weight) {
    // 0 haric [0, 100] disindaki agirliklar yuzde/agirlik mantigina aykiridir.
    if (weight <= 0.0 || weight > 100.0) {
        throw std::invalid_argument("Degerlendirme agirligi 0 ile 100 arasinda (0 haric) olmalidir.");
    }
}
// Degerlendirmenin adini kopyalamadan (const referans) dondurur; nesne durumunu degistirmez.
const std::string& Assessment::getName() const {
    return name;
}
// Degerlendirmenin agirlik degerini dondurur.
double Assessment::getWeight() const {
    return weight;
}
// Verilen ham/guncel notun [0, getMaxScore()] araliginda kaldigini kontrol eder.
// Ust sinir turetilmis sinifin getMaxScore() implementasyonuna gore dinamik belirlenir.
// Aralik disindaki degerlerde std::out_of_range firlatarak hatali hesaplamalari onler.
void Assessment::validateScore(double score) const {
    double maxScore = getMaxScore();
    if (score < 0.0 || score > maxScore) {
        throw std::out_of_range("Gecersiz not: Not 0 ile " + std::to_string(maxScore) + " arasinda olmalidir.");
    }
}
// Oncelikle notun gecerliligini dogrular; temel sinifta gecme/kalma kosulu tanimli
// olmadigindan varsayilan olarak true doner. Sinav/odev gibi alt siniflar kendi
// basari esiklerini uygulamak icin bu metodu override etmelidir.
bool Assessment::isPassing(double score) const {
    validateScore(score);
    return true;
}