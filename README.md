# Menaxhimi i stokut të mallrave (C++)

Projekt në C++17 për menaxhimin e stokut të mallrave. Klasa `Inventar` mban produktet
(ID, emri, sasia, minimumi) dhe lejon pranimin e mallit, largimin e tij dhe gjetjen e
produkteve që kanë rënë në nivelin minimal. Inventari mund të ruhet automatikisht në një
skedar teksti.

Projekt për lëndën "Veglat bazë softuerike" (Projekti 4), Universiteti i Prishtinës.

## Funksionet kryesore

| Funksioni | Përshkrimi |
|-----------|------------|
| `shtoProdukt(id, emri, sasia, minimumi)` | Shton një produkt të ri |
| `pranoMall(id, sasia)` | Rrit stokun; sasia duhet të jetë > 0 |
| `largoMall(id, sasia)` | Zvogëlon stokun; sasia duhet të jetë > 0 dhe jo mbi stokun aktual |
| `sasia(id)` | Kthen sasinë aktuale |
| `produktetNeMinimum()` | Kthen produktet me sasi <= minimumi, të renditura sipas ID-së |
| `ruaj()` / `ngarko()` | Ruan/ngarkon skedarin (thirren automatikisht) |

Gabimet raportohen me përjashtime: `std::invalid_argument` (të dhëna të pavlefshme),
`std::out_of_range` (ID që nuk ekziston ose stok i pamjaftueshëm) dhe
`std::runtime_error` (problem me skedarin). Kontrollet bëhen para çdo ndryshimi, ndaj një
kërkesë e pavlefshme nuk e ndryshon stokun.

## Struktura e projektit

```
include/stoku.h      deklarimi i klasës Inventar
src/stoku.cpp        implementimi
tests/test_stoku.cpp testet
CMakeLists.txt       ndërtimi me CMake
```

## Si ta nisësh projektin lokalisht

Duhen një kompajler me C++17 (g++, clang++ ose MSVC), CMake 3.14+ dhe Git.

```bash
git clone https://github.com/altingashi11/AltinGashi.git
cd AltinGashi

cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

Nëse gjithçka shkon mirë, testi shfaq "Të gjitha testet kaluan." Mund ta ekzekutosh edhe
drejtpërdrejt me `./build/test_stoku`.

Shembull përdorimi:

```cpp
#include "stoku.h"

Inventar inv("stoku.txt");          // ruhet automatikisht në skedar
inv.shtoProdukt("P1", "Qumësht", 20, 5);
inv.largoMall("P1", 16);
for (const auto& p : inv.produktetNeMinimum()) { /* ... */ }
```

## Si të kontribuosh

1. Merr ndryshimet më të reja: `git checkout main && git pull`.
2. Krijo një branch për punën tënde: `git checkout -b feature/emri-i-ndryshimit`.
3. Bëj ndryshimet dhe shto teste kur është e nevojshme. Sigurohu që `ctest` kalon.
4. Bëj commits të vogla me mesazhe të qarta, p.sh. `git commit -m "Shto fshiProdukt"`.
5. Ngarko branch-in: `git push -u origin feature/emri-i-ndryshimit`.
6. Hap një Pull Request drejt `main` në GitHub dhe përshkruaj çfarë ke ndryshuar.
7. Të paktën një anëtar tjetër i ekipit e rishikon (code review), diskutohet dhe pastaj
   bashkohet (merge) në `main`.

Rregulla: mos bëj push drejtpërdrejt në `main`; çdo ndryshim kalon përmes një Pull Request-i.
