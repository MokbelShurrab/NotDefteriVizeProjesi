#include "harf_notu.hpp"

#include <cmath>
#include <string>

namespace okul {

double yuvarla2(double deger) {
    return std::round(deger * 100.0) / 100.0;
}

std::string harfNotu(double ortalama)
{
    ortalama = yuvarla2(ortalama);

    if (ortalama >= 90) return "AA";
    if (ortalama >= 85) return "BA";
    if (ortalama >= 80) return "BB";
    if (ortalama >= 75) return "CB";
    if (ortalama >= 70) return "CC";
    if (ortalama >= 65) return "DC";
    if (ortalama >= 60) return "DD";
    if (ortalama >= 50) return "FD";
    return "FF";
}

double dortlukNot(const std::string& harf) {
    if (harf == "AA") return 4.00;
    else if (harf == "BA") return 3.50;
    else if (harf == "BB") return 3.00;
    else if (harf == "CB") return 2.50;
    else if (harf == "CC") return 2.00;
    else if (harf == "DC") return 1.50;
    else if (harf == "DD") return 1.00;
    else if (harf == "FD") return 0.50;
    else return 0.00;
}

}
