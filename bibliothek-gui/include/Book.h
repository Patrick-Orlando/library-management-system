#pragma once

#include <string>

#include "Medium.h"

// Klasse für die Bücher als Spezialisierung von Medium
class Book : public Medium
{
    // Autor(en) des Buches
    std::string _author;
    // Auflage
    std::string _edition;

public:
    // Standardkonstruktor
    Book(std::string author = "", std::string title = "", std::string publisher = "", int year_of_publication = 0, std::string edition = "", int copies = 1);
    // das Buch auf der Konsole ausgeben
    void print() const override;
    std::string get_author() const override { return _author; }
    Medium *clone() const override;
};
