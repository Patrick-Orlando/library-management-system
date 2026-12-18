#pragma once

#include <ostream>
#include <string>

// Klasse für Datumsangaben
class Date {
    int _day, _month, _year;

public:
    Date(int = 0, int = 0, int = 0);
    // Konvertierkonstruktor für String (Format TT.MM.JJJJ)
    Date(const std::string &datum);
    Date operator+(int days);
    friend std::ostream &operator<<(std::ostream &, const Date &);
};
