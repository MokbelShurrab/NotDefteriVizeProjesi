#include "proje.hpp"

#include <utility>

namespace okul {

Proje::Proje(std::string ad, double agirlik, double rapor, double sunum)
    : Degerlendirme(ad, agirlik)
{
    rapor_ = rapor;
    sunum_ = sunum;
}

double Proje::puan() const {
    double p = 0.40 * rapor_ + 0.60 * sunum_;  // rapor 40 sunum 60
    return p;
}

std::string Proje::tur() const { return "Proje"; }

}
