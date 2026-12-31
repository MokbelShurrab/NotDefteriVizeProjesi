#include "ders_kaydi.hpp"
#include "harf_notu.hpp"

namespace okul {

double DersKaydi::ortalama() const {
    double toplam = 0;
    for (const auto& d : bilesenler_) {
        double p = d->puan();
        double a = d->agirlik();
        toplam = toplam + p * a / 100.0;  // her tür kendi puanını verir
    }
    return yuvarla2(toplam);
}

double DersKaydi::agirlikToplami() const
{
    double toplam = 0;
    for (const auto& d : bilesenler_) {
        toplam += d->agirlik();
    }
    return toplam;
}

bool DersKaydi::agirlikTamMi() const {
    double t = agirlikToplami();
    t = yuvarla2(t);
    if (t == 100.0) return true;
    return false;
}

}
