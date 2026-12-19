#include "stoku.h"

#include <fstream>
#include <sstream>
#include <stdexcept>

Inventar::Inventar(std::string rruga) : rruga_(rruga) {
    ngarko();
}

// Gjen produktin me këtë ID, ose hedh gabim nëse nuk ekziston.
Produkt& Inventar::gjej(const std::string& id) {
    auto it = produktet_.find(id);
    if (it == produktet_.end()) {
        throw std::out_of_range("Produkti me ID '" + id + "' nuk ekziston.");
    }
    return it->second;
}

const Produkt& Inventar::gjej(const std::string& id) const {
    auto it = produktet_.find(id);
    if (it == produktet_.end()) {
        throw std::out_of_range("Produkti me ID '" + id + "' nuk ekziston.");
    }
    return it->second;
}

void Inventar::shtoProdukt(const std::string& id, const std::string& emri,
                           int sasia, int minimumi) {
    if (id.empty() || sasia < 0 || minimumi < 0) {
        throw std::invalid_argument("Të dhëna të pavlefshme për produktin.");
    }
    if (produktet_.count(id) > 0) {
        throw std::invalid_argument("Produkti me ID '" + id + "' ekziston tashmë.");
    }
    produktet_[id] = Produkt{id, emri, sasia, minimumi};
    ruaj();
}

void Inventar::pranoMall(const std::string& id, int sasia) {
    if (sasia <= 0) {
        throw std::invalid_argument("Sasia duhet të jetë më e madhe se zero.");
    }
    gjej(id).sasia += sasia;
    ruaj();
}

void Inventar::largoMall(const std::string& id, int sasia) {
    if (sasia <= 0) {
        throw std::invalid_argument("Sasia duhet të jetë më e madhe se zero.");
    }
    Produkt& p = gjej(id);
    if (sasia > p.sasia) {
        throw std::out_of_range("Stoku nuk mjafton për '" + id + "'.");
    }
    p.sasia -= sasia;
    ruaj();
}

int Inventar::sasia(const std::string& id) const {
    return gjej(id).sasia;
}

std::vector<Produkt> Inventar::produktetNeMinimum() const {
    std::vector<Produkt> rezultati;
    for (const auto& [id, p] : produktet_) {
        if (p.sasia <= p.minimumi) {
            rezultati.push_back(p);
        }
    }
    return rezultati;
}

// Shkruan një produkt për rresht: id, emri, sasia, minimumi (të ndara me TAB).
void Inventar::ruaj() const {
    if (rruga_.empty()) return;  // pa skedar, inventari mbahet vetëm në memorie
    std::ofstream out(rruga_);
    if (!out) {
        throw std::runtime_error("Nuk mund të ruhet skedari '" + rruga_ + "'.");
    }
    for (const auto& [id, p] : produktet_) {
        out << p.id << '\t' << p.emri << '\t' << p.sasia << '\t' << p.minimumi << '\n';
    }
}

// Lexon skedarin e ruajtur më parë (nëse ekziston).
void Inventar::ngarko() {
    if (rruga_.empty()) return;
    std::ifstream in(rruga_);
    if (!in) return;  // skedari nuk ekziston ende, fillojmë bosh

    produktet_.clear();
    std::string rreshti;
    while (std::getline(in, rreshti)) {
        std::stringstream ss(rreshti);
        Produkt p;
        std::getline(ss, p.id, '\t');
        std::getline(ss, p.emri, '\t');
        if (!(ss >> p.sasia >> p.minimumi) || p.id.empty()) {
            throw std::runtime_error("Skedari '" + rruga_ + "' është i dëmtuar.");
        }
        produktet_[p.id] = p;
    }
}
