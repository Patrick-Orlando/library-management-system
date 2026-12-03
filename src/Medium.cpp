#include "Medium.h"

#include <iostream>

using namespace std;

Medium::Medium(string title, string publisher, int year_of_publication, int copies)
    : _title(title), _publisher(publisher), _year_of_publication(year_of_publication), _lender(nullptr),
      _copies(copies), _available(copies), _borrow_count(0), _rating_sum(0), _rating_count(0) {}
string Medium::get_title() const {
    return _title;
}

Person *Medium::get_lender() const {

    return _lender;
}

bool Medium::check_out(Person &p, Date date_of_check_out, Date date_of_return){
    if(_available <= 0){
        return false;
    }
    _available--;
    _borrow_count++;
    _lender = &p;
    _date_of_check_out = date_of_check_out;
    _date_of_return = date_of_return;
    return true;
}

bool Medium::give_back(int rating){
    if(_available >= _copies || rating < 0 || rating > 5){
        return false;
    }
    _available++;
    _rating_sum += rating;
    _rating_count++;
    if(_available == _copies){
        _lender = nullptr;
    }
    return true;
}

void Medium::add_copies(int n){
    if(n > 0){
        _copies += n;
        _available += n;
    }
}

bool Medium::remove_copies(int n){
    if(n <= 0 || n > _available){
        return false;
    }
    _copies -= n;
    _available -= n;
    return true;
}

int Medium::get_copies() const { return _copies; }

void Medium::print_status() const {
    cout << "Exemplare:     " << _available << " von " << _copies << " verfügbar" << endl;
    cout << "Ausgeliehen:   " << _borrow_count << "x" << endl;
    cout << "Bewertung:     ";
    if(_rating_count == 0){
        cout << "-" << endl;
    }
    else{
        cout << (double)_rating_sum / _rating_count << " Sterne (" << _rating_count << " Bewertungen)" << endl;
    }
}

void Medium::print_statistics() const {
    cout << _title << ": " << _borrow_count << "x ausgeliehen, Bewertung: ";
    if(_rating_count == 0){
        cout << "-" << endl;
    }
    else{
        cout << (double)_rating_sum / _rating_count << " Sterne" << endl;
    }
}

void Medium::print() const{}

Medium::~Medium() {}
