#pragma once

#include <string>

// Klasse für Personen, die Medien leihen können
class Person {
    std::string _name;
    int _check_out_duration;
public:
    Person(std::string name, int check_out_duration = 0);
    int get_check_out_duration() const;
    std::string get_name() const;
};
