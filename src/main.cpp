#include "harf_notu.hpp"
#include "not_defteri.hpp"
#include "odev.hpp"
#include "proje.hpp"
#include "sinav.hpp"

#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

int menuSecimiOku()
{
    int secim = -1;
    while (!(cin >> secim)) {  // harf yazılırsa patlamasın
        if (cin.eof()) {
            return 0;
        }
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Lütfen bir sayı girin: ";
    }
    cin.ignore(10000, '\n');
    return secim;
}

string satirOku(const string& yazi) {
    cout << yazi;
    string satir;
    getline(cin, satir);
    return satir;
}

double sayiOku(const string& yazi)
{
    while (true) {
        istringstream giris(satirOku(yazi));
        double x = 0;
        if (giris >> x) return x;
        cout << "sayı gir lazım\n";
    }
}

int tamSayiOku(const string& yazi) {
    while (true)
    {
        istringstream giris(satirOku(yazi));
        int x = 0;
        if (giris >> x) {
            return x;
        }
        cout << "tam sayı gir\n";
    }
}

void menuyuYaz() {
    cout << "====== NotDefteri ======\n";
    cout << "1) Öğrenci ekle 2) Ders tanımla 3) Derse kaydet\n";
    cout << "4) Not gir 5) Karne göster 6) Ders raporu\n";
    cout << "7) Örnek veri yükle 0) Çıkış\n";
}

void karneyiYaz(const okul::Ogrenci& ogrenci, const okul::Karne& karne) {
    cout << "--- Karne: " << ogrenci << " ---\n";
    cout << fixed << setprecision(1);
    for (const auto& kayit : karne.kayitlar()) {
        const auto& ders = kayit->ders();
        cout << ders.kod << " " << ders.ad << " (" << ders.kredi << " kredi)\n";
        for (const auto& d : kayit->bilesenler()) {
            cout << d->tur() << " " << d->ad() << " %"
                 << (int)d->agirlik() << " " << d->puan()
                 << d->ayrinti() << "\n";
        }
        if (!kayit->bilesenler().empty() && !kayit->agirlikTamMi()) {
            cout << "Uyarı: ağırlık toplamı 100 değil ("
                 << kayit->agirlikToplami() << ")\n";
        }
        cout << "Ortalama: " << kayit->ortalama()
             << " Harf: " << okul::harfNotu(kayit->ortalama()) << "\n";
    }
    cout << setprecision(2) << "GANO: " << karne.gano() << "\n";
}

void dersRaporuYaz(const okul::NotDefteri& defter, const string& kod)
{
    auto ders = defter.dersBul(kod);
    if (!ders) {
        cout << "böyle ders yok\n";
        return;
    }

    vector<double> notlar;
    for (const auto& o : defter.ogrenciler()) {
        const okul::Karne* karne = defter.karneBul(o.no());
        if (!karne) continue;
        const okul::DersKaydi* kayit = karne->kayitBul(kod);
        if (kayit && !kayit->bilesenler().empty()) {
            notlar.push_back(kayit->ortalama());
        }
    }

    if (notlar.empty()) {
        cout << "bu derste not yok\n";
        return;
    }

    double toplam = 0;
    double enYuksek = notlar[0];
    double enDusuk = notlar[0];
    for (int i = 0; i < (int)notlar.size(); i++) {
        toplam = toplam + notlar[i];
        if (notlar[i] > enYuksek) enYuksek = notlar[i];
        if (notlar[i] < enDusuk) enDusuk = notlar[i];
    }

    cout << fixed << setprecision(1);
    cout << ders->kod << " " << ders->ad << " raporu\n";
    cout << "Ortalama: " << okul::yuvarla2(toplam / notlar.size()) << "\n";
    cout << "En yüksek: " << enYuksek << "\n";
    cout << "En düşük: " << enDusuk << "\n";
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    okul::NotDefteri defter;
    int secim = -1;

    while (true) {
        menuyuYaz();
        cout << "Seçiminiz: ";
        secim = menuSecimiOku();

        if (secim == 0) {
            break;
        }
        else if (secim == 1) {
            string no = satirOku("Öğrenci no: ");
            string ad = satirOku("Ad: ");
            string soyad = satirOku("Soyad: ");
            okul::Ogrenci o(no, ad, soyad);
            if (!o.gecerliMi()) {
                cout << "olmadı, no 9 hane olsun ad da boş olmasın\n";
            } else if (!defter.ogrenciEkle(o)) {
                cout << "eklenmedi, belki zaten var\n";
            } else {
                cout << "tamam eklendi\n";
            }
        }
        else if (secim == 2) {
            string kod = satirOku("Ders kodu: ");
            string ad = satirOku("Ders adı: ");
            int kredi = tamSayiOku("Kredi: ");
            defter.dersEkle(kod, ad, kredi);
            cout << "ders tamam\n";
        }
        else if (secim == 3) {
            string no = satirOku("Öğrenci no: ");
            string kod = satirOku("Ders kodu: ");
            if (defter.derseKaydet(no, kod) == nullptr) {
                cout << "kayıt olmadı, öğrenci ya da ders yok\n";
            }
            else {
                cout << "kaydoldu\n";
            }
        }
        else if (secim == 4) {
            string no = satirOku("Öğrenci no: ");
            string kod = satirOku("Ders kodu: ");
            int tur = tamSayiOku("Tür (1 Sınav, 2 Ödev, 3 Proje): ");
            string ad = satirOku("Değerlendirme adı: ");
            double agirlik = sayiOku("Ağırlık (%): ");
            bool ok = false;

            if (tur == 1) {
                double ham = sayiOku("Puan: ");
                ok = defter.notEkle(no, kod, make_unique<okul::Sinav>(ad, agirlik, ham));
            }
            else if (tur == 2) {
                double ham = sayiOku("Ham puan: ");
                int gec = tamSayiOku("Gecikme günü: ");
                ok = defter.notEkle(no, kod, make_unique<okul::Odev>(ad, agirlik, ham, gec));
            }
            else if (tur == 3) {
                double rapor = sayiOku("Rapor puanı: ");
                double sunum = sayiOku("Sunum puanı: ");
                ok = defter.notEkle(no, kod, make_unique<okul::Proje>(ad, agirlik, rapor, sunum));
            }
            else {
                cout << "tür yanlış\n";
                continue;
            }

            if (!ok) {
                cout << "not girilemedi\n";
            } else {
                const okul::Karne* karne = defter.karneBul(no);
                if (karne != nullptr) {
                    const okul::DersKaydi* kayit = karne->kayitBul(kod);
                    if (kayit && !kayit->agirlikTamMi()) {
                        cout << "Uyarı: ağırlık toplamı 100 değil ("
                             << kayit->agirlikToplami() << ")\n";
                    }
                }
                cout << "not tamam\n";
            }
        }
        else if (secim == 5) {
            string no = satirOku("Öğrenci no: ");
            const okul::Ogrenci* o = defter.ogrenciBul(no);
            const okul::Karne* karne = defter.karneBul(no);
            if (o == nullptr || karne == nullptr) {
                cout << "öğrenci yok\n";
            } else {
                karneyiYaz(*o, *karne);
            }
        }
        else if (secim == 6) {
            string kod = satirOku("Ders kodu: ");
            dersRaporuYaz(defter, kod);
        }
        else if (secim == 7) {
            defter.ornekVeriEkle();
            cout << "Örnek veri yüklendi.\n";
        }
        else {
            cout << "öyle bir seçenek yok\n";
        }
    }

    return 0;
}
