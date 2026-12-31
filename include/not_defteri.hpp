#pragma once

#include "karne.hpp"
#include "liste.hpp"
#include "ogrenci.hpp"

#include <memory>
#include <string>
#include <utility>
#include <vector>

namespace okul {

class NotDefteri {
public:
    bool ogrenciEkle(Ogrenci ogrenci);
    std::shared_ptr<DersTanimi> dersEkle(std::string kod, std::string ad, int kredi);
    DersKaydi* derseKaydet(const std::string& ogrenciNo, const std::string& dersKodu);
    DersKaydi* derseKaydet(const std::string& ogrenciNo,
                           const std::shared_ptr<DersTanimi>& ders);

    bool notEkle(const std::string& ogrenciNo, const std::string& dersKodu,
                 std::unique_ptr<Degerlendirme> degerlendirme);

    Ogrenci* ogrenciBul(const std::string& no);
    const Ogrenci* ogrenciBul(const std::string& no) const;
    std::shared_ptr<DersTanimi> dersBul(const std::string& kod);
    std::shared_ptr<const DersTanimi> dersBul(const std::string& kod) const;

    Karne* karneBul(const std::string& no);
    const Karne* karneBul(const std::string& no) const;

    void ornekVeriEkle();

    const Liste<Ogrenci>& ogrenciler() const { return ogrenciler_; }

private:
    Liste<Ogrenci> ogrenciler_;
    std::vector<std::shared_ptr<DersTanimi>> dersler_;
    std::vector<std::pair<std::string, Karne>> karneler_;
};

}
