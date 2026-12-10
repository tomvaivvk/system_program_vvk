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

```powershell
dotnet run --project .\gui\StudentResultsGui.csproj
```

## Paleidimas ir komandos

```powershell
.\build\Release\studentai_v01.exe
.\build\Release\studentai_v02.exe generate data
.\build\Release\studentai_v02.exe data\studentai_1000.txt all results
.\build\Release\studentai_v10.exe data\studentai_1000.txt all results_v1
```


dotnet run --project .\gui\tomas_vaitkus.csproj
