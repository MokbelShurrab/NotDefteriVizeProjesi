#include "not_defteri.hpp"

#include "odev.hpp"
#include "proje.hpp"
#include "sinav.hpp"

#include <utility>

using namespace std;

namespace okul {

bool NotDefteri::ogrenciEkle(Ogrenci ogrenci) {
    if (!ogrenci.gecerliMi()) {
        return false;  // saçma no veya boş ad gelirse alma
    }
    if (ogrenciBul(ogrenci.no()) != nullptr) {
        return false;
    }

    string no = ogrenci.no();
    ogrenciler_.ekleSona(ogrenci);
    karneler_.push_back(make_pair(no, Karne{}));
    return true;
}

shared_ptr<DersTanimi> NotDefteri::dersEkle(string kod, string ad, int kredi)
{
    shared_ptr<DersTanimi> mevcut = dersBul(kod);
    if (mevcut) {
        return mevcut;  // aynı ders varsa kopyalama
    }
    shared_ptr<DersTanimi> ders = make_shared<DersTanimi>();
    ders->kod = kod;
    ders->ad = ad;
    ders->kredi = kredi;
    dersler_.push_back(ders);
    return ders;
}

DersKaydi* NotDefteri::derseKaydet(const string& ogrenciNo, const shared_ptr<DersTanimi>& ders) {
    if (ogrenciBul(ogrenciNo) == nullptr) return nullptr;
    if (!ders) return nullptr;

    Karne* karne = karneBul(ogrenciNo);
    if (karne == nullptr) {
        return nullptr;
    }

    DersKaydi* mevcut = karne->kayitBul(ders->kod);
    if (mevcut != nullptr) {
        return mevcut;
    }

    shared_ptr<const DersTanimi> paylasilan = ders;
    DersKaydi& yeni = karne->kayitEkle(make_unique<DersKaydi>(paylasilan));
    return &yeni;
}

DersKaydi* NotDefteri::derseKaydet(const string& ogrenciNo, const string& dersKodu) {
    return derseKaydet(ogrenciNo, dersBul(dersKodu));
}

bool NotDefteri::notEkle(const string& ogrenciNo, const string& dersKodu,
                         unique_ptr<Degerlendirme> degerlendirme) {
    if (degerlendirme == nullptr) {
        return false;
    }
    DersKaydi* kayit = derseKaydet(ogrenciNo, dersKodu);
    if (!kayit) return false;
    *kayit += move(degerlendirme);
    return true;
}

Ogrenci* NotDefteri::ogrenciBul(const string& no) {
    for (auto& o : ogrenciler_) {  // düz dolaş, az kişi var zaten
        if (o.no() == no) return &o;
    }
    return nullptr;
}

const Ogrenci* NotDefteri::ogrenciBul(const string& no) const {
    for (const auto& o : ogrenciler_) {
        if (o.no() == no) {
            return &o;
        }
    }
    return 0;
}

shared_ptr<DersTanimi> NotDefteri::dersBul(const string& kod) {
    for (int i = 0; i < (int)dersler_.size(); i++) {
        if (dersler_[i]->kod == kod) {
            return dersler_[i];
        }
    }
    return nullptr;
}

shared_ptr<const DersTanimi> NotDefteri::dersBul(const string& kod) const {
    for (auto& d : dersler_) {
        if (d->kod == kod) return d;
    }
    return nullptr;
}

Karne* NotDefteri::karneBul(const string& no)
{
    for (auto& cift : karneler_) {
        if (cift.first == no) {
            return &cift.second;
        }
    }
    return nullptr;
}

const Karne* NotDefteri::karneBul(const string& no) const {
    for (const auto& cift : karneler_) {
        if (cift.first == no) return &cift.second;
    }
    return nullptr;
}

void NotDefteri::ornekVeriEkle() {
    auto yg = dersEkle("BILB2001", "Yazılım Geliştirme I", 5);
    auto mat = dersEkle("MAT1001", "Matematik I", 4);

    ogrenciEkle(Ogrenci("202612345", "Ayşe", "Yılmaz"));
    ogrenciEkle(Ogrenci("202612346", "Mehmet", "Kaya"));
    ogrenciEkle(Ogrenci("202612347", "Zeynep", "Demir"));

    Karne* k = karneBul("202612345");
    if (k && k->kayitBul("BILB2001") == nullptr) {
        DersKaydi* kayit = derseKaydet("202612345", yg);
        *kayit += make_unique<Sinav>("Ara Sınav", 40, 78);
        *kayit += make_unique<Odev>("Lab Ödevleri", 20, 90, 1);
        *kayit += make_unique<Proje>("Dönem Projesi", 40, 85, 90);
    }

    k = karneBul("202612346");
    if (k && k->kayitBul("BILB2001") == nullptr) {
        DersKaydi* kayit = derseKaydet("202612346", yg);
        *kayit += make_unique<Sinav>("Ara Sınav", 40, 55);
        *kayit += make_unique<Odev>("Lab Ödevleri", 20, 60, 0);
        *kayit += make_unique<Proje>("Dönem Projesi", 40, 50, 58);
    }
    if (k && k->kayitBul("MAT1001") == nullptr) {
        DersKaydi* kayit = derseKaydet("202612346", mat);
        *kayit += make_unique<Sinav>("Vize", 40, 70);
        *kayit += make_unique<Sinav>("Final", 60, 80);
    }

    k = karneBul("202612347");
    if (k != nullptr && k->kayitBul("BILB2001") == nullptr) {
        DersKaydi* kayit = derseKaydet("202612347", yg);
        *kayit += make_unique<Sinav>("Ara Sınav", 40, 92);
        *kayit += make_unique<Odev>("Lab Ödevleri", 20, 95, 0);
        *kayit += make_unique<Proje>("Dönem Projesi", 40, 90, 94);
    }
}

}
