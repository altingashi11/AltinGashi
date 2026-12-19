#pragma once

#include <map>
#include <string>
#include <vector>

// Një produkt në inventar.
struct Produkt {
    std::string id;
    std::string emri;
    int sasia = 0;     // sasia aktuale në stok
    int minimumi = 0;  // pragu minimal; sasia <= minimumi konsiderohet "në minimum"
};

// Menaxhon stokun e mallrave.
//
// Gabimet raportohen me përjashtime (exceptions):
//   std::invalid_argument - sasi zero/negative, të dhëna të pavlefshme, ID ekzistuese
//   std::out_of_range     - ID që nuk ekziston, ose largim mbi stokun e disponueshëm
//   std::runtime_error    - gabim gjatë leximit/ruajtjes së skedarit
//
// Nëse ndryshimi dështon, gjendja e inventarit mbetet e pandryshuar.
class Inventar {
public:
    // Nëse `rruga` nuk është bosh, inventari ngarkohet nga ai skedar (nëse ekziston)
    // dhe ruhet automatikisht pas çdo ndryshimi.
    explicit Inventar(std::string rruga = "");

    void shtoProdukt(const std::string& id, const std::string& emri,
                     int sasia, int minimumi);

    // Pranon mall në stok. Sasia duhet të jetë > 0.
    void pranoMall(const std::string& id, int sasia);

    // Largon mall nga stoku. Sasia duhet të jetë > 0 dhe <= stokut aktual.
    void largoMall(const std::string& id, int sasia);

    int sasia(const std::string& id) const;

    // Produktet me sasi <= minimumi, të renditura sipas ID-së.
    std::vector<Produkt> produktetNeMinimum() const;

    // Ruan/ngarkon manualisht (përdoret nga konstruktori dhe pas çdo ndryshimi).
    void ruaj() const;
    void ngarko();

private:
    Produkt& gjej(const std::string& id);
    const Produkt& gjej(const std::string& id) const;
    void ruajNeseKerkohet() const;

    std::map<std::string, Produkt> produktet_;
    std::string rruga_;
};
