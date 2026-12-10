# Studentų galutinių balų programa

Projektas suskirstytas pagal užduotyje nurodytas versijas ir terminus. Kiekvienas etapas turi atskirą paleidžiamą programą; bendri `Student` duomenų tipai ir failų skaitymo funkcijos yra `common/` kataloge.

## Versijų dalys

### v0.1 (terminas 2026-10-01)

- `v0.1/main.cpp` – rankinis įvedimas, atsitiktinių pažymių generavimas arba studentų nuskaitymas iš failo.
- `common/Student.h` – `Student` klasė, ND pažymiai saugomi `std::vector`; pateiktas kopijavimo konstruktorius, kopijavimo priskyrimo operatorius ir destruktorius (Rule of Three), `>>`/`<<` operatoriai, vidurkio ir medianos skaičiavimas.
- `common/StudentIO.h` – bendras failo skaitymas ir lentelės rašymas.
- Rezultatai surikiuojami pagal pavardę, po to pagal vardą. Vartotojas pasirenka, ar galutinis pažymys skaičiuojamas pagal ND vidurkį, ar pagal ND medianą.

Paleidus programą pasirinkite `1` (rankinis įvedimas), `2` (generavimas) arba `3` (failas). Bandomajam duomenų failui naudokite `kursiokai.txt`. Failo formate pirmi du laukai yra vardas ir pavardė, po jų eina vienas ar daugiau ND pažymių, o paskutinis skaičius yra egzamino pažymys. Pirmoji antraštės eilutė praleidžiama. Pažymiai turi būti sveikieji skaičiai nuo 0 iki 10.

### v0.2 (terminas 2026-10-15)

- `v0.2/main.cpp` – penkių duomenų rinkinių generavimas (1 tūkst., 10 tūkst., 100 tūkst., 1 mln. ir 10 mln. įrašų), studentų skaidymas pagal 5.0 ribą, atskirų failų rašymas ir laiko matavimas.
- Galima palyginti `vector`, `list` ir `deque`. Matuojami nuskaitymas, skaidymas ir dviejų rezultatų failų rašymas.
- Suderinamumo pastaba: nors failų rašymas nėra priklausomas nuo konteinerio, užduotyje reikalaujama atskirai užfiksuoti ir šį laiką, todėl jis pateikiamas kaip atskiras matavimas.

### v1.0 (terminas 2026-10-31)

- `v1.0/main.cpp` – palyginamos abi strategijos visiems trims konteineriams: kopijavimas į du konteinerius ir neišlaikiusiųjų perkėlimas į vieną konteinerį bei ištrynimas iš pradinio.
- Vektoriui papildomai lyginami paprastas ciklas, `std::partition` ir `std::stable_partition`.
- Atminties sąnaudos yra apytikris įvertis: `vector` atveju įskaičiuojama alokuota `Student` vietų talpa, o kituose konteineriuose – aktyvūs `Student` objektai; pridedamos vardų ir ND talpos. `list` mazgų, `deque` blokų, alokatoriaus bei algoritmo laikinų buferių papildomos sąnaudos neįskaičiuotos. Vektoriaus talpa po `erase` susitraukti neprivalo, todėl strategijų palyginimas rodo ir šios talpos įtaką. Atlikite kelis paleidimus ir rezultatus vertinkite pagal savo kompiuterio konfigūraciją; README tyčia nepateikia išgalvotų spartos skaičių.

## Sukūrimas (Build)

Reikalingas C++17 palaikantis kompiliatorius ir CMake 3.16 arba naujesnis.

```powershell
cmake -S . -B build
cmake --build build --config Release
```

Windows Visual Studio generatoriuje vykdomieji failai paprastai atsiranda `build/Release/` kataloge; kitose konfigūracijose – `build/`.

## Grafinė sąsaja (Windows Forms)

`gui/StudentResultsGui.csproj` yra atskira Windows Forms grafinės sąsajos programa. Reikalingas .NET 8 SDK ir Windows Desktop palaikymas. Paleiskite iš PowerShell arba Visual Studio terminalo:

```powershell
dotnet run --project .\gui\StudentResultsGui.csproj
```

Viršutinėje įvesties `TextBox` srityje galima įrašyti arba įklijuoti studentų eilutes (vardas, pavardė, ND pažymiai ir paskutinis egzamino pažymys) arba pasirinkti tekstinį failą mygtuku „Atidaryti failą...“. Antraštės eilutė praleidžiama. Pasirinkite vidurkį arba medianą ir spauskite „Skaičiuoti“; surikiuoti rezultatai rodomi apatinėje `TextBox` srityje. Mygtukas „Išsaugoti rezultatą...“ leidžia pasirinkti išvesties failo vietą.

## Paleidimas ir komandos

```powershell
.\build\Release\studentai_v01.exe
.\build\Release\studentai_v02.exe generate data
.\build\Release\studentai_v02.exe data\studentai_1000.txt all results
.\build\Release\studentai_v10.exe data\studentai_1000.txt all results_v1
```

Jeigu CMake sukuria vykdomuosius failus tiesiogiai `build/` kataloge, pakeiskite kelią į `.\build\studentai_v0X.exe`.

- Komanda `v0.2 generate [katalogas]` sukuria visus penkis failus. 10 mln. įrašų failas užima daug vietos ir gali būti kuriamas ilgai, todėl generavimas paleidžiamas tik vartotojui paprašius.
- Komanda `v0.2 <failas> <all|vector|list|deque> [rezultatų katalogas]` matuoja pasirinktą konteinerį.
- Komanda `v1.0` priima tokius pačius failo, konteinerio ir rezultatų katalogo argumentus.

Duomenų generavimo ir matavimo laikai išvedami į konsolę milisekundėmis. Pakartojamų bandymų išvestį galima nukreipti į atskirus tekstinius failus, pavyzdžiui:

```powershell
.\build\Release\studentai_v02.exe data\studentai_1000.txt all results *> v02_1000.txt
```

Fiksuokite kompiuterio procesoriaus / atminties konfigūraciją, kompiliatoriaus versiją ir `Release` konfigūraciją, o kiekvienam failo dydžiui bandymus kartokite kelis kartus. Generavimo laiką pateikia `generate` komanda; likusių fazių matavimai pateikiami vykdant benchmark komandą.

## Rezultatų / leidimų suvestinė

| Etapas | Terminas | Ką atlikti / palyginti | Rezultatai |
|---|---|---|---|
| v0.1 | 2026-10-01 | Klasė, Rule of Three, įvedimas, atsitiktiniai pažymiai, vidurkis/mediana, failas | Užfiksuoti testų paleidimuose |
| v0.2 | 2026-10-15 | 5 dydžių duomenys, 2 grupės, failų ir STL konteinerių testai | Užfiksuoti kiekvienam failui |
| v1.0 | 2026-10-31 | Dvi dalijimo strategijos, atminties įvertis, vektoriaus algoritmai | Užfiksuoti kiekvienam konteineriui / algoritmui |

Prieš pateikimą įkelkite į GitHub tik šaltinio failus, `CMakeLists.txt`, `README.md` ir, jei reikia, nedidelį testinį duomenų failą. Dideli sugeneruoti duomenų rinkiniai ir `build/` katalogas neturėtų būti keliami. GitHub repozitorijas, žymas ir leidimus (angl. *releases*) sukurkite atskirai pagal kurso reikalavimus.
