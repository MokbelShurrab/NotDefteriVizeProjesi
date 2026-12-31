#pragma once

#include <memory>
#include <utility>

namespace okul {

template<typename T>
struct Dugum {
    T deger;
    std::unique_ptr<Dugum<T>> sonraki;
};

template<typename T>
class ListeYineleyici {
public:
    explicit ListeYineleyici(Dugum<T>* dugum) : dugum_(dugum) {}

    T& operator*() const { return dugum_->deger; }

    ListeYineleyici& operator++() {
        dugum_ = dugum_->sonraki.get();
        return *this;
    }

    bool operator!=(const ListeYineleyici& d) const { return dugum_ != d.dugum_; }

private:
    Dugum<T>* dugum_;  // buna bakıyo sadece, silmiyo
};

template<typename T>
class ListeSabitYineleyici {
public:
    explicit ListeSabitYineleyici(const Dugum<T>* dugum) { dugum_ = dugum; }

    const T& operator*() const { return dugum_->deger; }

    ListeSabitYineleyici& operator++()
    {
        dugum_ = dugum_->sonraki.get();
        return *this;
    }

    bool operator!=(const ListeSabitYineleyici& d) const {
        return dugum_ != d.dugum_;
    }

private:
    const Dugum<T>* dugum_;
};

template<typename T>
class Liste {
public:
    Liste() = default;
    Liste(const Liste&) = delete;
    Liste& operator=(const Liste&) = delete;
    Liste(Liste&&) noexcept = default;
    Liste& operator=(Liste&&) noexcept = default;

    void ekleSona(T deger) {
        auto yeniDugum = std::unique_ptr<Dugum<T>>(
            new Dugum<T>{std::move(deger), nullptr});
        Dugum<T>* ham = yeniDugum.get();  // önce ham al, yoksa son_ null kalır
        if (bas_ == nullptr) {
            bas_ = std::move(yeniDugum);
        }
        else {
            son_->sonraki = std::move(yeniDugum);
        }
        son_ = ham;
    }

    ListeYineleyici<T> begin() { return ListeYineleyici<T>(bas_.get()); }
    ListeYineleyici<T> end() { return ListeYineleyici<T>(nullptr); }
    ListeSabitYineleyici<T> begin() const {
        return ListeSabitYineleyici<T>(bas_.get());
    }
    ListeSabitYineleyici<T> end() const {
        return ListeSabitYineleyici<T>(nullptr);
    }

private:
    std::unique_ptr<Dugum<T>> bas_;
    Dugum<T>* son_ = nullptr;  // sona bakıyo diye eklemek hızlı
};

}
