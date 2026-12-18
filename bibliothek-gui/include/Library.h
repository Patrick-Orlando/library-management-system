#pragma once

#include <string>
#include <vector>

#include "Date.h"
#include "Medium.h"
#include "Person.h"

// Die Klasse Library verweist auf alle Medien (Bücher),
// die von Personen ausgeliehen werden können.
class Library
{
    // maximale Anzahl der Medien im Katalog
    const unsigned int _c_maximal_number_of_media;
    // Der Medienkatalog
    std::vector<Medium*> media;

public:
    // Standardkonstruktor
    Library(int maximal_number_of_media = 1000);
    // Kopien im Katalog wieder freigeben
    ~Library();
    Library(const Library &) = delete;
    Library &operator=(const Library &) = delete;

    // Kopie eines Buches in den Katalog der Bibliothek eintragen
    // Die maximale Anzahl an Medien darf nicht überschritten werden
    void procure_medium(Medium &medium);

    // alle Medien auf der Konsole ausgeben,
    // die im Titel das Suchwort enthalten
    void search_medium(std::string search_word);

    // im Medium mit der Nummer number, die Person p als Ausleiher
    // eintragen mit von-Datum d und bis-Datum d+p.ausleihdauer
    bool check_out_medium(int number, Person &p, Date d);

    // Medium zurückgeben und mit 0-5 Sternen bewerten
    bool return_medium(int number, int rating);

    // Exemplare hinzufügen bzw. entfernen
    // (wird das letzte Exemplar entfernt, verschwindet das Medium aus dem Katalog)
    void add_copies(int number, int n);
    void remove_copies(int number, int n);

    // Statistik (Ausleihhäufigkeit, Durchschnittsbewertung) ausgeben
    void print_statistics() const;

    // Lesezugriff auf den Katalog (für die GUI)
    const std::vector<Medium*> &get_media() const { return media; }

    // alle Medien in der Konsole ausgeben
    void print() const;
};
