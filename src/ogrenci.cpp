#include "ogrenci.hpp"

#include <cctype>
#include <ostream>
#include <utility>

namespace okul {

Ogrenci::Ogrenci(std::string no, std::string ad, std::string soyad)
    : no_(std::move(no)), ad_(std::move(ad)), soyad_(std::move(soyad))
{
}

bool Ogrenci::gecerliMi() const {
    if (no_.size() != 9) return false;
    if (ad_.empty()) return false;

    for (int i = 0; i < (int)no_.size(); i++) {
        unsigned char c = no_[i];
        if (!std::isdigit(c)) {
            return false;
        }
    }
    return true;
}

std::ostream& operator<<(std::ostream& os, const Ogrenci& o) {
    os << o.ad_ << " " << o.soyad_ << " (" << o.no_ << ")";
    return os;
}

}
