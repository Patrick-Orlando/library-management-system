# Bibliothek

Eine Konsolenanwendung in C++, mit der Bücher in einer Bibliothek registriert, ausgeliehen, zurückgegeben und bewertet werden können. Die Anwendung erfasst außerdem, wie oft ein Buch ausgeliehen wurde und wie die Durchschnittsbewertung ausfällt.

Die ursprüngliche Aufgabenstellung liegt in [`docs/Requirements.pdf`](docs/Requirements.pdf).

## Funktionen

| Anforderung | Umsetzung |
|---|---|
| Neue Bücher registrieren | Titel, Autor, Jahr, Auflage, Verlag und Anzahl der Exemplare |
| Buch ausleihen | Nur möglich, solange ein Exemplar verfügbar ist |
| Buch zurückgeben und bewerten | Bewertung von 0 bis 5 Sternen |
| Statistik | Ausleihhäufigkeit und Durchschnittsbewertung pro Buch |
| Buch bzw. Exemplare entfernen | Entfernt verfügbare Exemplare, das letzte Exemplar entfernt das Buch aus dem Katalog |
| Exemplare hinzufügen | Erhöht die Anzahl der Exemplare eines vorhandenen Buches |
| Bedienung | Konsolenmenü, die Klasse `Library` dient zugleich als API |

Zusätzlich gibt es eine Suche nach Titeln und die Anzeige des gesamten Katalogs.

## Projektstruktur

```
bibliothek/
├── docs/
│   └── Requirements.pdf
├── include/
│   ├── Book.h
│   ├── Date.h
│   ├── Library.h
│   ├── Medium.h
│   └── Person.h
├── src/
│   ├── Book.cpp
│   ├── Date.cpp
│   ├── Library.cpp
│   ├── Medium.cpp
│   ├── Person.cpp
│   └── main.cpp
├── CMakeLists.txt
└── README.md
```

## Klassen

| Klasse | Aufgabe |
|---|---|
| `Person` | Ausleiher mit Name und Leihdauer in Tagen |
| `Date` | Einfaches Datum, Eingabe im Format `TT.MM.JJJJ` |
| `Medium` | Abstrakte Basisklasse mit Exemplaren, Ausleihe, Rückgabe und Statistik |
| `Book` | Spezialisierung von `Medium` mit Autor und Auflage |
| `Library` | Katalog, der alle Operationen bereitstellt (registrieren, suchen, ausleihen, zurückgeben, Exemplare verwalten, Statistik) |

## Bauen und starten

Voraussetzung ist ein C++11-fähiger Compiler, zum Beispiel `g++`.

**Mit CMake:**

```bash
cmake -S . -B build
cmake --build build
./build/bibliothek
```

**Direkt mit g++:**

```bash
g++ -std=c++11 -Iinclude src/*.cpp -o bibliothek
./bibliothek
```

## Bedienung

Nach dem Start erscheint ein Menü. Mit der Nummer wählst du eine Funktion aus, danach fragt das Programm die nötigen Angaben nacheinander ab.

```
===== Bibliothek =====
 1) Katalog anzeigen
 2) Medium suchen
 3) Buch registrieren
 4) Medium ausleihen
 5) Medium zurückgeben und bewerten
 6) Exemplare hinzufügen
 7) Exemplare entfernen
 8) Statistik anzeigen
 0) Beenden
```

Beim Start enthält der Katalog sechs Bücher. Medien werden über ihre Nummer im Katalog angesprochen, die du bei "Katalog anzeigen" oder "Medium suchen" siehst.

## Hinweise und Einschränkungen

- Es gibt einen festen Benutzer ("Peter") mit 30 Tagen Leihdauer.
- Wird ein Buch registriert, dessen Titel schon im Katalog steht, werden nur die Exemplare addiert.
- Es lassen sich nur Exemplare entfernen, die gerade nicht ausgeliehen sind.
- Nach dem Entfernen eines Buches aus dem Katalog rücken die Nummern der folgenden Bücher nach.
- Bei mehreren ausgeliehenen Exemplaren wird nur der zuletzt eingetragene Ausleiher angezeigt.
- Die Datumsrechnung ist vereinfacht und geht von Monaten mit 30 Tagen aus.
- Die Daten werden nicht gespeichert und sind nach dem Beenden verloren.
