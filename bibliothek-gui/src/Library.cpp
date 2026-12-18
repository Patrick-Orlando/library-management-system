#include "Library.h"

#include <iostream>

using namespace std;

Library::Library(int maximal_number_of_media): _c_maximal_number_of_media(maximal_number_of_media) {}

Library::~Library() {
    for(size_t i = 0; i < media.size(); i++){
        delete media[i];
    }
}

void Library::procure_medium(Medium &medium) {

    // Ist das Medium schon im Katalog, werden nur Exemplare hinzugefügt
    for(size_t i = 0; i < media.size(); i++){
        if(media[i]->get_title() == medium.get_title()){
            media[i]->add_copies(medium.get_copies());
            return;
        }
    }

    if(media.size() < _c_maximal_number_of_media){
        media.push_back(medium.clone());
    }
    else{
        cout << "Katalog voll, Medium nicht aufgenommen." << endl;
    }

}

void Library::search_medium(string search_word){

    size_t index = 0;
    bool found = false;

    cout << "Suche nach " << '"' << search_word << '"' << " " << "Ergebnis:" << '\n' << "---------------------------------------" << '\n' << endl;
    while(index < media.size()){
        if (media[index]->get_title().find(search_word) != string::npos){
            cout << "Medium " << index << ":" << endl;
            media[index]->print();
            found = true;
        }
        index++;
    }

    if(!found){
        cout << "Nicht gefunden: Kein Medium enthält \"" << search_word << "\" im Titel." << endl << endl;
    }

    cout << "---------------------------------------" << '\n' << endl;
}

bool Library::check_out_medium(int number, Person &p, Date d) {
    if(number < 0 || number >= (int)media.size()){
        cout << "Medium " << number << " existiert nicht." << endl;
        return false;
    }
    if(!media[number]->check_out(p, d, d + p.get_check_out_duration())){
        cout << "Medium " << number << " (" << media[number]->get_title() << ") ist derzeit nicht verfügbar." << endl;
        return false;
    }
    return true;
}

bool Library::return_medium(int number, int rating) {
    if(number < 0 || number >= (int)media.size()){
        cout << "Medium " << number << " existiert nicht." << endl;
        return false;
    }
    if(!media[number]->give_back(rating)){
        cout << "Rückgabe von Medium " << number << " nicht möglich (nicht ausgeliehen oder Bewertung nicht 0-5)." << endl;
        return false;
    }
    return true;
}

void Library::add_copies(int number, int n) {
    if(number < 0 || number >= (int)media.size()){
        cout << "Medium " << number << " existiert nicht." << endl;
        return;
    }
    media[number]->add_copies(n);
}

void Library::remove_copies(int number, int n) {
    if(number < 0 || number >= (int)media.size()){
        cout << "Medium " << number << " existiert nicht." << endl;
        return;
    }
    if(!media[number]->remove_copies(n)){
        cout << "Es können nur verfügbare Exemplare entfernt werden." << endl;
        return;
    }
    if(media[number]->get_copies() == 0){
        delete media[number];
        media.erase(media.begin() + number);
    }
}

void Library::print_statistics() const {
    cout << "Statistik:" << '\n' << "---------------------------------------" << '\n' << endl;
    for(size_t i = 0; i < media.size(); i++){
        cout << "Medium " << i << ": ";
        media[i]->print_statistics();
    }
    cout << "---------------------------------------" << '\n' << endl;
}

void Library::print() const {
    size_t index = 0;

    cout << "Bibliothekskatalog:" << '\n' << "---------------------------------------" << '\n' << endl;

    while(index < media.size()){
        cout << "Medium " << index << ":" << endl;
        media[index]->print();
        index++;
    }

    cout << "---------------------------------------" << '\n' << endl;

}
