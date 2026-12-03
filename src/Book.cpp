#include "Book.h"

#include <iostream>

using namespace std;

Book::Book(string author, string title, string publisher, int year_of_publication, string edition, int copies): Medium(title, publisher, year_of_publication, copies), _author(author), _edition(edition) {}

void Book::print() const{

    Person *lender_ptr = get_lender();

    cout << "Autor:         " << _author << endl;
    cout << "Titel:         " << _title << endl;
    cout << "Verlag:        " << _publisher << endl;
    cout << "Auflage:       " << _edition << endl;
    cout << "Jahr:          " << _year_of_publication << endl;
   if(lender_ptr != nullptr){
    cout << "Ausleiher:     " << lender_ptr->get_name() << " " << "von: " << _date_of_check_out << " " << "bis: " << _date_of_return << endl;
    }
    else{
        cout << "Ausleiher:     " << "-" << endl;
    }
    print_status();
    cout << endl;
}

Medium* Book::clone() const{
    return new Book(*this);
}
