#include <iostream>
#include <sstream>
#include <string>

#include "Book.h"
#include "Date.h"
#include "Library.h"
#include "Person.h"

using namespace std;

// Hilfsfunktionen für Eingaben
string read_line(const string &prompt)
{
    string line;
    cout << prompt;
    getline(cin, line);
    return line;
}

int read_int(const string &prompt)
{
    while(true){
        string line = read_line(prompt);
        stringstream ss(line);
        int value;
        if(ss >> value){
            return value;
        }
        if(!cin){
            return 0;   // Eingabe beendet
        }
        cout << "Bitte eine Zahl eingeben." << endl;
    }
}

int main()
{
    // Bibliothek mit 100 Plätzen initialisieren
    Library library(100);
    // Startbestand
    Book b1("U. Breymann", "C++ - Eine Einführung", "Hanser", 2016, "1. Auflage", 2);
    Book b2("U. Breymann", "Der C++ Programmierer", "Hanser", 2017, "1. Auflage", 1);
    Book b3("Rainer Grimm", "C++20, Get the details", "Leanpub", 2021, "1. Auflage", 1);
    Book b4("Bartłomiej Filipek", "C++17 in detail", "Leanbub", 2018, "1. Auflage", 1);
    Book b5("Timothy Gallwey", "The Inner Game of Tennis", "Pan", 2015, "1. Auflage", 1);
    Book b6("Brad Gilbert", "Winning Ugly – Mentale Kriegsführung im Tennis", "riva", 2021, "1. Auflage", 1);
    library.procure_medium(b1);
    library.procure_medium(b2);
    library.procure_medium(b3);
    library.procure_medium(b4);
    library.procure_medium(b5);
    library.procure_medium(b6);
    // Der eine Benutzer
    Person user("Peter", 30);

    // Menü
    int choice = -1;
    while(choice != 0){
        cout << endl;
        cout << "===== Bibliothek =====" << endl;
        cout << " 1) Katalog anzeigen" << endl;
        cout << " 2) Medium suchen" << endl;
        cout << " 3) Buch registrieren" << endl;
        cout << " 4) Medium ausleihen" << endl;
        cout << " 5) Medium zurückgeben und bewerten" << endl;
        cout << " 6) Exemplare hinzufügen" << endl;
        cout << " 7) Exemplare entfernen" << endl;
        cout << " 8) Statistik anzeigen" << endl;
        cout << " 0) Beenden" << endl;
        if(!cin){
            break;
        }
        choice = read_int("Auswahl: ");
        cout << endl;

        if(choice == 1){
            library.print();
        }
        else if(choice == 2){
            library.search_medium(read_line("Suchwort: "));
        }
        else if(choice == 3){
            string author = read_line("Autor: ");
            string title = read_line("Titel: ");
            string publisher = read_line("Verlag: ");
            int year = read_int("Jahr: ");
            string edition = read_line("Auflage: ");
            int copies = read_int("Anzahl Exemplare: ");
            if(copies < 1){
                cout << "Mindestens 1 Exemplar nötig." << endl;
            }
            else{
                Book b(author, title, publisher, year, edition, copies);
                library.procure_medium(b);
                cout << "Buch registriert." << endl;
            }
        }
        else if(choice == 4){
            int number = read_int("Nummer des Mediums: ");
            string date = read_line("Datum (TT.MM.JJJJ): ");
            library.check_out_medium(number, user, Date(date));
        }
        else if(choice == 5){
            int number = read_int("Nummer des Mediums: ");
            int rating = read_int("Bewertung (0-5 Sterne): ");
            library.return_medium(number, rating);
        }
        else if(choice == 6){
            int number = read_int("Nummer des Mediums: ");
            int n = read_int("Anzahl hinzuzufügender Exemplare: ");
            library.add_copies(number, n);
        }
        else if(choice == 7){
            int number = read_int("Nummer des Mediums: ");
            int n = read_int("Anzahl zu entfernender Exemplare: ");
            library.remove_copies(number, n);
        }
        else if(choice == 8){
            library.print_statistics();
        }
        else if(choice != 0){
            cout << "Ungültige Auswahl." << endl;
        }
    }
    cout << "Auf Wiedersehen!" << endl;
}
