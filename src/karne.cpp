#include "karne.hpp"
#include "harf_notu.hpp"

namespace okul {

DersKaydi& Karne::kayitEkle(std::unique_ptr<DersKaydi> kayit) {
    kayitlar_.push_back(std::move(kayit));
    return *kayitlar_.back();
}

DersKaydi* Karne::kayitBul(const std::string& dersKodu)
{
    for (auto& k : kayitlar_) {
        if (k->ders().kod == dersKodu) {
            return k.get();
        }
    }
    return nullptr;
}

const DersKaydi* Karne::kayitBul(const std::string& dersKodu) const {
    for (int i = 0; i < (int)kayitlar_.size(); i++) {
        if (kayitlar_[i]->ders().kod == dersKodu) return kayitlar_[i].get();
    }
    return nullptr;
}

double Karne::gano() const {
    double agirlikli = 0;
    int krediToplam = 0;

    for (const auto& k : kayitlar_) {
        int kredi = k->ders().kredi;
        if (kredi <= 0) continue;

        std::string harf = harfNotu(k->ortalama());
        agirlikli += dortlukNot(harf) * kredi;
        krediToplam = krediToplam + kredi;
    }

    if (krediToplam == 0) {
        return 0;
    }
    double g = agirlikli / krediToplam;
    return yuvarla2(g);
}

}
