#include "odev.hpp"

#include <sstream>
#include <utility>

namespace okul {

Odev::Odev(std::string ad, double agirlik, double ham, int gecikmeGun)
    : Degerlendirme(std::move(ad), agirlik), ham_(ham), gecikmeGun_(gecikmeGun) {}

double Odev::puan() const {
    double p = ham_ - 10.0 * gecikmeGun_;  // her gün 10 puan gidiyo
    if (p < 0) {
        p = 0;
    }
    return p;
}

std::string Odev::tur() const {
    return "Ödev";
}

std::string Odev::ayrinti() const {
    std::ostringstream os;
    os << " (ham " << ham_ << ", " << gecikmeGun_ << " gün gecikme)";
    return os.str();
}

}
