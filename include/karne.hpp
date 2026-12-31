#pragma once

#include "ders_kaydi.hpp"

#include <memory>
#include <string>
#include <vector>

namespace okul {

class Karne {
public:
    DersKaydi& kayitEkle(std::unique_ptr<DersKaydi> kayit);
    DersKaydi* kayitBul(const std::string& dersKodu);
    const DersKaydi* kayitBul(const std::string& dersKodu) const;

    double gano() const;
    const std::vector<std::unique_ptr<DersKaydi>>& kayitlar() const {
        return kayitlar_;
    }

private:
    std::vector<std::unique_ptr<DersKaydi>> kayitlar_;
};

}
