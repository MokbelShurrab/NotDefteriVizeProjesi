#pragma once

#include "degerlendirme.hpp"
#include "ders_tanimi.hpp"

#include <memory>
#include <vector>

namespace okul {

class DersKaydi {
public:
    explicit DersKaydi(std::shared_ptr<const DersTanimi> ders)
        : ders_(std::move(ders)) {}

    DersKaydi& operator+=(std::unique_ptr<Degerlendirme> d) {
        bilesenler_.push_back(std::move(d));  // not artık kaydın
        return *this;
    }

    double ortalama() const;
    double agirlikToplami() const;
    bool agirlikTamMi() const;

    const DersTanimi& ders() const { return *ders_; }
    const std::vector<std::unique_ptr<Degerlendirme>>& bilesenler() const {
        return bilesenler_;
    }

private:
    std::shared_ptr<const DersTanimi> ders_;
    std::vector<std::unique_ptr<Degerlendirme>> bilesenler_;
};

}
