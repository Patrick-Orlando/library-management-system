#pragma once

#include <string>

#include "Date.h"
#include "Person.h"

// Klasse für die Medien, die in der Bibliothek ausgeliehen werden können
class Medium
{

protected:
    // Titel des Mediums
    const std::string _title;
    // Verlag, der das Medium herausgibt
    const std::string _publisher;
    // Jahr, in dem das Medium veröffentlicht wurde
    const int _year_of_publication;
    // ausgeliehen am
    Date _date_of_check_out;
    // ausgeliehen bis
    Date _date_of_return;
    // ausgeliehen von (zuletzt)
    Person *_lender;
    // Anzahl Exemplare insgesamt / aktuell verfügbar
    int _copies;
    int _available;
    // Statistik
    int _borrow_count;
    int _rating_sum;
    int _rating_count;
    // Exemplare, Ausleihzahl und Durchschnittsbewertung ausgeben
    void print_status() const;

public:
    // Konstruktor
    Medium(std::string title = "", std::string publisher = "", int year_of_publication = 0, int copies = 1);
    virtual ~Medium();
    // Titel zurückliefern
    std::string get_title() const;
    // Getter für die GUI
    virtual std::string get_author() const { return ""; }
    int get_available() const { return _available; }
    int get_borrow_count() const { return _borrow_count; }
    int get_rating_count() const { return _rating_count; }
    double get_average_rating() const { return _rating_count == 0 ? 0.0 : (double)_rating_sum / _rating_count; }
    // Ausleiher zurückliefern
    Person *get_lender() const;
    // das Medium "ausleihen", d.h. Person p, date_of_check_out und date_of_return eintragen
    // liefert false, wenn kein Exemplar verfügbar ist
    bool check_out(Person &p, Date date_of_check_out, Date date_of_return);
    // Exemplar zurückgeben und bewerten (0-5 Sterne)
    bool give_back(int rating);
    // Exemplare hinzufügen / entfernen (nur verfügbare)
    void add_copies(int n);
    bool remove_copies(int n);
    int get_copies() const;
    // Statistik ausgeben
    void print_statistics() const;
    // Medium in der Konsole ausgeben
    virtual void print() const;
    virtual Medium *clone() const = 0;
};
