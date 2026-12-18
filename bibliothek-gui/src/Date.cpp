#include "Date.h"

#include <sstream>

using namespace std;

Date::Date(int d, int m, int y)
	: _day(d), _month(m), _year(y)
{
}

Date::Date(const string &datum)
    : _day(0), _month(0), _year(0)
{
    stringstream s_stream(datum);
    char trenner = '.';

    s_stream >> _day >> trenner >> _month >> trenner >> _year;
}

Date Date::operator+(int days)
{
	// Tag und Monat ab 0 zählen, damit es keinen Tag 0 gibt
	int abs_date = (_day - 1) + (_month - 1) * 30 + _year * 360;
	abs_date += days;
	int y = abs_date / 360;
	abs_date = abs_date % 360;
	int m = abs_date / 30 + 1;
	abs_date = abs_date % 30;
	int d = abs_date + 1;

	return Date(d, m, y);
}

ostream& operator<<(ostream& os, const Date& d)
{
	os << d._day << "." << d._month << "." << d._year;
	return os;
}
