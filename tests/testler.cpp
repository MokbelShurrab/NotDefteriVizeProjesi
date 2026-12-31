#include "harf_notu.hpp"
#include "liste.hpp"
#include "not_defteri.hpp"
#include "odev.hpp"
#include "ogrenci.hpp"
#include "proje.hpp"
#include "sinav.hpp"

#include <cassert>
#include <iostream>
#include <sstream>

int main()
{
    okul::Ogrenci kotu("12", "", "Yılmaz");
    assert(!kotu.gecerliMi());

    okul::Ogrenci a("202612345", "Ayşe", "Yılmaz");
    okul::Ogrenci b("202612345", "Ali", "Kaya");
    assert(a.gecerliMi());
    assert(a == b);
    assert((a <=> b) == 0);

    std::ostringstream os;
    os << a;
    assert(os.str() == "Ayşe Yılmaz (202612345)");

    okul::Odev lab("Lab", 20, 90, 1);
    assert(lab.puan() == 80);

    auto ders = std::make_shared<okul::DersTanimi>(
        okul::DersTanimi{"BILB2001", "Yazılım Geliştirme I", 5});
    okul::DersKaydi kayit(ders);
    kayit += std::make_unique<okul::Sinav>("Ara Sınav", 40, 78);
    kayit += std::make_unique<okul::Odev>("Lab Ödevleri", 20, 90, 1);
    kayit += std::make_unique<okul::Proje>("Dönem Projesi", 40, 85, 90);
    assert(kayit.ortalama() == 82.4);
    assert(okul::harfNotu(82.4) == "BB");
    assert(okul::harfNotu(49.9) == "FF");
    assert(okul::harfNotu(89.99999999) == "AA");

    okul::Karne bosKarne;
    assert(bosKarne.gano() == 0.0);

    okul::Karne karne;
    okul::DersKaydi& k = karne.kayitEkle(std::make_unique<okul::DersKaydi>(ders));
    k += std::make_unique<okul::Sinav>("Ara Sınav", 40, 78);
    k += std::make_unique<okul::Odev>("Lab Ödevleri", 20, 90, 1);
    k += std::make_unique<okul::Proje>("Dönem Projesi", 40, 85, 90);
    assert(karne.gano() == 3.00);

    okul::Liste<okul::Ogrenci> bosListe;
    int bosSayi = 0;
    for (const auto& o : bosListe) {
        (void)o;
        bosSayi++;
    }
    assert(bosSayi == 0);

    okul::Liste<okul::Ogrenci> liste;
    liste.ekleSona(a);
    liste.ekleSona(okul::Ogrenci("202612346", "Mehmet", "Kaya"));
    int n = 0;
    for (const auto& o : liste) {
        (void)o;
        n++;
    }
    assert(n == 2);

    okul::NotDefteri defter;
    defter.ornekVeriEkle();
    const okul::Karne* ayse = defter.karneBul("202612345");
    assert(ayse != nullptr);
    assert(ayse->kayitBul("BILB2001")->ortalama() == 82.4);
    assert(ayse->gano() == 3.00);

    std::cout << "Tüm testler geçti\n";
    return 0;
}
