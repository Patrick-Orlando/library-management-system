Patrick-Orlando
library-management-system
Repository navigation
Code
Issues
9
 (9)
Pull requests
Agents
Actions
Projects
Security and quality
Insights
Settings
Files
Go to file
t
T
README.md
library-management-system
/
README.md
in
main

Edit

Preview
Indent mode

Spaces
Indent size

2
Line wrap mode

Soft wrap
Editing README.md file contents
1
2
3
4
5
6
7
8
9
10
11
12
13
14
15
16
17
18
19
20
21
22
23
24
25
26
27
28
29
30
31
32
33
34
35
36
37
38
39
40
41
42
43
44
45
46
47
48
49
50
51
52
53
54
55
56
57
58
59
60
61
62
63
64
65
66
67
68
69
70
71
72
73
74
75
76
77
78
79
80
81
82
83
84
85
86
87
88
89
90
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
Use Control + Shift + m to toggle the tab key moving focus. Alternatively, use esc then tab to move to the next interactive element on the page.
Keine ausgewählt
Attach files by dragging & dropping, selecting or pasting them.
