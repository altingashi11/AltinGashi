#include "stoku.h"

#include <cstdio>
#include <iostream>
#include <stdexcept>
#include <string>

static int deshtime = 0;

#define CHECK(kushti)                                                              \
    do {                                                                           \
        if (!(kushti)) {                                                           \
            std::cerr << "DËSHTIM " << __FILE__ << ":" << __LINE__ << "  " #kushti \
                      << "\n";                                                     \
            ++deshtime;                                                            \
        }                                                                          \
    } while (0)

#define CHECK_THROWS(tipi, shprehja)                       \
    do {                                                   \
        bool u_hodh = false;                               \
        try {                                              \
            shprehja;                                      \
        } catch (const tipi&) {                            \
            u_hodh = true;                                 \
        } catch (...) {                                    \
        }                                                  \
        if (!u_hodh) {                                     \
            std::cerr << "DËSHTIM " << __FILE__ << ":"     \
                      << __LINE__ << "  pritej " #tipi "\n"; \
            ++deshtime;                                    \
        }                                                  \
    } while (0)

static Inventar krijo() {
    Inventar inv;
    inv.shtoProdukt("A1", "Topa basketbolli", 10, 3);
    inv.shtoProdukt("B2", "Fanella", 5, 5);
    return inv;
}

static void testPranim() {
    Inventar inv = krijo();
    inv.pranoMall("A1", 4);
    CHECK(inv.sasia("A1") == 14);
    CHECK_THROWS(std::invalid_argument, inv.pranoMall("A1", 0));
    CHECK_THROWS(std::invalid_argument, inv.pranoMall("A1", -2));
    CHECK_THROWS(std::out_of_range, inv.pranoMall("XX", 1));
    CHECK(inv.sasia("A1") == 14);  // asnjë ndryshim pas dështimit
}

static void testLargim() {
    Inventar inv = krijo();
    inv.largoMall("A1", 10);  // largim i të gjithë stokut është i lejuar
    CHECK(inv.sasia("A1") == 0);
    CHECK_THROWS(std::invalid_argument, inv.largoMall("B2", 0));
    CHECK_THROWS(std::invalid_argument, inv.largoMall("B2", -1));
    CHECK_THROWS(std::out_of_range, inv.largoMall("XX", 1));
}

static void testStokuNukMjafton() {
    Inventar inv = krijo();
    CHECK_THROWS(std::out_of_range, inv.largoMall("B2", 6));
    CHECK(inv.sasia("B2") == 5);  // stoku mbetet i paprekur
    inv.largoMall("B2", 5);
    CHECK_THROWS(std::out_of_range, inv.largoMall("B2", 1));
    CHECK(inv.sasia("B2") == 0);
}

static void testMinimumi() {
    Inventar inv = krijo();
    auto l = inv.produktetNeMinimum();
    CHECK(l.size() == 1 && l[0].id == "B2");  // 5 <= 5
    inv.largoMall("A1", 7);                   // 3 <= 3
    l = inv.produktetNeMinimum();
    CHECK(l.size() == 2 && l[0].id == "A1" && l[1].id == "B2");
    inv.pranoMall("B2", 1);                   // 6 > 5
    l = inv.produktetNeMinimum();
    CHECK(l.size() == 1 && l[0].id == "A1");
}

static void testRuajtja() {
    const std::string rruga = "test_inventar.tmp.txt";
    std::remove(rruga.c_str());
    {
        Inventar inv(rruga);
        inv.shtoProdukt("A1", "Topa basketbolli", 10, 3);
        inv.pranoMall("A1", 5);
        inv.largoMall("A1", 2);
        CHECK_THROWS(std::out_of_range, inv.largoMall("A1", 100));
    }
    {
        Inventar inv(rruga);  // ngarkohet nga skedari
        CHECK(inv.sasia("A1") == 13);
        inv.largoMall("A1", 13);
    }
    {
        Inventar inv(rruga);
        CHECK(inv.sasia("A1") == 0);
        CHECK(inv.produktetNeMinimum().size() == 1);
    }
    std::remove(rruga.c_str());
}

int main() {
    testPranim();
    testLargim();
    testStokuNukMjafton();
    testMinimumi();
    testRuajtja();
    if (deshtime == 0) {
        std::cout << "Të gjitha testet kaluan.\n";
        return 0;
    }
    std::cerr << deshtime << " kontrolle dështuan.\n";
    return 1;
}
