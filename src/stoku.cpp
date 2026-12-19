#include "stoku.h"

#include <cstdio>
#include <fstream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <utility>

namespace {

bool kaNdarese(const std::string& s) {
    return s.find_first_of("\t\r\n") != std::string::npos;
}

void kontrolloSasine(int sasia) {
    if (sasia <= 0) {
        throw std::invalid_argument("Sasia duhet të jetë më e madhe se zero.");
    }
}

}  // namespace

Inventar::Inventar(std::string rruga) : rruga_(std::move(rruga)) {
    if (!rruga_.empty()) {
        std::ifstream test(rruga_);
        if (test.good()) {
            test.close();
            ngarko();
        }
    }
}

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
    if (id.empty() || kaNdarese(id) || kaNdarese(emri)) {
        throw std::invalid_argument("ID ose emri i pavlefshëm.");
    }
    if (sasia < 0 || minimumi < 0) {
        throw std::invalid_argument("Sasia dhe minimumi nuk mund të jenë negative.");
    }
    if (produktet_.count(id)) {
        throw std::invalid_argument("Produkti me ID '" + id + "' ekziston tashmë.");
    }
    produktet_[id] = Produkt{id, emri, sasia, minimumi};
    try {
        ruajNeseKerkohet();
    } catch (...) {
        produktet_.erase(id);
        throw;
    }
}

void Inventar::pranoMall(const std::string& id, int sasia) {
    kontrolloSasine(sasia);
    Produkt& p = gjej(id);
    if (p.sasia > std::numeric_limits<int>::max() - sasia) {
        throw std::invalid_argument("Sasia totale tejkalon kufirin e lejuar.");
    }
    p.sasia += sasia;
    try {
        ruajNeseKerkohet();
    } catch (...) {
        p.sasia -= sasia;
        throw;
    }
}

void Inventar::largoMall(const std::string& id, int sasia) {
    kontrolloSasine(sasia);
    Produkt& p = gjej(id);
    if (sasia > p.sasia) {
        throw std::out_of_range("Stoku nuk mjafton për '" + id + "': kërkohen " +
                                std::to_string(sasia) + ", disponohen " +
                                std::to_string(p.sasia) + ".");
    }
    p.sasia -= sasia;
    try {
        ruajNeseKerkohet();
    } catch (...) {
        p.sasia += sasia;
        throw;
    }
}

int Inventar::sasia(const std::string& id) const {
    return gjej(id).sasia;
}

std::vector<Produkt> Inventar::produktetNeMinimum() const {
    std::vector<Produkt> rezultati;
    for (const auto& [id, p] : produktet_) {  // std::map është i renditur sipas ID-së
        if (p.sasia <= p.minimumi) {
            rezultati.push_back(p);
        }
    }
    return rezultati;
}

void Inventar::ruajNeseKerkohet() const {
    if (!rruga_.empty()) {
        ruaj();
    }
}

// Format: një produkt për rresht, fusha të ndara me TAB: id  emri  sasia  minimumi
void Inventar::ruaj() const {
    if (rruga_.empty()) {
        throw std::runtime_error("Inventari nuk ka rrugë skedari për ruajtje.");
    }
    const std::string perkohshem = rruga_ + ".tmp";
    {
        std::ofstream out(perkohshem, std::ios::trunc);
        if (!out) {
            throw std::runtime_error("Nuk mund të hapet '" + perkohshem + "' për shkrim.");
        }
        for (const auto& [id, p] : produktet_) {
            out << p.id << '\t' << p.emri << '\t' << p.sasia << '\t' << p.minimumi << '\n';
        }
        out.flush();
        if (!out) {
            throw std::runtime_error("Gabim gjatë shkrimit në '" + perkohshem + "'.");
        }
    }
    // Zëvendësim i sigurt: skedari i vjetër nuk prishet nëse shkrimi dështon.
    if (std::rename(perkohshem.c_str(), rruga_.c_str()) != 0) {
        std::remove(perkohshem.c_str());
        throw std::runtime_error("Nuk mund të ruhet '" + rruga_ + "'.");
    }
}

void Inventar::ngarko() {
    if (rruga_.empty()) {
        throw std::runtime_error("Inventari nuk ka rrugë skedari për ngarkim.");
    }
    std::ifstream in(rruga_);
    if (!in) {
        throw std::runtime_error("Nuk mund të hapet '" + rruga_ + "' për lexim.");
    }
    std::map<std::string, Produkt> i_ri;
    std::string rreshti;
    int nr = 0;
    while (std::getline(in, rreshti)) {
        ++nr;
        if (rreshti.empty()) continue;
        std::vector<std::string> fushat;
        std::stringstream ss(rreshti);
        std::string fusha;
        while (std::getline(ss, fusha, '\t')) fushat.push_back(fusha);
        if (fushat.size() != 4) {
            throw std::runtime_error("Rreshti " + std::to_string(nr) + " është i pavlefshëm.");
        }
        Produkt p;
        try {
            p = Produkt{fushat[0], fushat[1], std::stoi(fushat[2]), std::stoi(fushat[3])};
        } catch (const std::exception&) {
            throw std::runtime_error("Rreshti " + std::to_string(nr) + " ka numra të pavlefshëm.");
        }
        if (p.id.empty() || p.sasia < 0 || p.minimumi < 0 || i_ri.count(p.id)) {
            throw std::runtime_error("Rreshti " + std::to_string(nr) + " ka të dhëna të pavlefshme.");
        }
        i_ri[p.id] = p;
    }
    produktet_ = std::move(i_ri);
}
