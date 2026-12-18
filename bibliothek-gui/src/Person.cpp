#include "Person.h"

using namespace std;

Person::Person(string name, int check_out_duration)
	:_name(name)
	, _check_out_duration(check_out_duration)
{
}

int Person::get_check_out_duration() const
{
	return  _check_out_duration;
}

string Person::get_name() const {
    return _name;
}
