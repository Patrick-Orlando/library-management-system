// Einfache Qt-Oberfläche für die Bibliothek
#include <QtWidgets>

#include "Book.h"
#include "Date.h"
#include "Library.h"
#include "Person.h"

// globale Variablen, damit alle Funktionen darauf zugreifen können
Library library(100);
Person user("Peter", 30);

QLabel *bookCount;
QTableWidget *catalogTable;
QTableWidget *borrowTable;
QTableWidget *returnTable;
QTableWidget *statsTable;

// die gleichen Startbücher wie in main.cpp
void addStartBooks()
{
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
}

QTableWidget *createTable()
{
    QTableWidget *table = new QTableWidget(0, 5);
    table->setHorizontalHeaderLabels({"Titel", "Autor", "Verfügbar", "Ausgeliehen", "Bewertung"});
    table->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    return table;
}

void fillTable(QTableWidget *table)
{
    const std::vector<Medium*> &media = library.get_media();
    table->setRowCount(media.size());

    for (int i = 0; i < (int)media.size(); i++) {
        Medium *m = media[i];
        QString rating = "-";
        if (m->get_rating_count() > 0) {
            rating = QString::number(m->get_average_rating(), 'f', 1) + " Sterne";
        }
        table->setItem(i, 0, new QTableWidgetItem(QString::fromStdString(m->get_title())));
        table->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(m->get_author())));
        table->setItem(i, 2, new QTableWidgetItem(QString("%1 von %2").arg(m->get_available()).arg(m->get_copies())));
        table->setItem(i, 3, new QTableWidgetItem(QString::number(m->get_borrow_count()) + "x"));
        table->setItem(i, 4, new QTableWidgetItem(rating));
    }
}

// nach jeder Änderung alles neu laden
void refresh()
{
    bookCount->setText(QString::number(library.get_media().size()));
    fillTable(catalogTable);
    fillTable(borrowTable);
    fillTable(returnTable);
    fillTable(statsTable);
}

QLabel *createTitle(QString text)
{
    QLabel *label = new QLabel(text);
    label->setObjectName("title");
    return label;
}

// eine der drei Karten auf der Übersicht
QFrame *createCard(QLabel *number, QString text)
{
    QFrame *card = new QFrame;
    card->setObjectName("card");
    QVBoxLayout *layout = new QVBoxLayout(card);
    number->setObjectName("number");
    layout->addWidget(number);
    layout->addWidget(new QLabel(text));
    return card;
}

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setStyle("Fusion");
    app.setStyleSheet(
        "QWidget { background: #f3f5f3; color: #1f2a24; font-size: 14px; }"
        "QLabel { background: transparent; }"
        "QListWidget { background: white; border: none; padding: 8px; }"
        "QListWidget::item { padding: 10px; border-radius: 6px; }"
        "QListWidget::item:selected { background: #e5efe8; color: #1f2a24; }"
        "#title { font-size: 24px; font-weight: bold; }"
        "#card { background: white; border-radius: 8px; }"
        "#number { font-size: 24px; font-weight: bold; }"
        "QPushButton { background: white; border: 1px solid #d5ddd7; border-radius: 6px; padding: 10px; }"
        "QPushButton:hover { background: #e5efe8; }"
        "QTableWidget, QLineEdit, QDateEdit, QSpinBox { background: white; }"
        "QTableWidget::item:selected { background: #cfe3d5; color: #1f2a24; }");

    addStartBooks();

    QWidget window;
    window.setWindowTitle("Libra - Bibliotheksverwaltung");
    window.resize(900, 600);

    // links das Menü, rechts die Seiten
    QListWidget *menu = new QListWidget;
    menu->addItems({"Übersicht", "Buchkatalog", "Ausleihe", "Rückgabe & Bewertung", "Statistik"});
    menu->setFixedWidth(200);
    QStackedWidget *pages = new QStackedWidget;

    QHBoxLayout *mainLayout = new QHBoxLayout(&window);
    mainLayout->addWidget(menu);
    mainLayout->addWidget(pages);

    // Seite 0: Übersicht
    QWidget *overview = new QWidget;
    QVBoxLayout *overviewLayout = new QVBoxLayout(overview);
    overviewLayout->addWidget(createTitle("Übersicht"));
    overviewLayout->addWidget(new QLabel("Willkommen zurück, Peter!"));

    bookCount = new QLabel;
    QHBoxLayout *cards = new QHBoxLayout;
    cards->addWidget(createCard(bookCount, "Bücher im Katalog"));
    cards->addWidget(createCard(new QLabel("30"), "Tage Leihdauer"));
    cards->addWidget(createCard(new QLabel("0–5"), "Sterne Bewertung"));
    overviewLayout->addLayout(cards);

    overviewLayout->addWidget(new QLabel("Was möchtest du machen?"));
    QStringList actions = {"Bücher suchen", "Buch ausleihen", "Buch zurückgeben", "Statistik ansehen"};
    QGridLayout *grid = new QGridLayout;
    for (int i = 0; i < 4; i++) {
        QPushButton *button = new QPushButton(actions[i]);
        button->setMinimumHeight(70);
        grid->addWidget(button, i / 2, i % 2);
        QObject::connect(button, &QPushButton::clicked, [menu, i]() { menu->setCurrentRow(i + 1); });
    }
    overviewLayout->addLayout(grid);
    overviewLayout->addStretch();
    pages->addWidget(overview);

    // Seite 1: Buchkatalog mit Suche
    QWidget *catalog = new QWidget;
    QVBoxLayout *catalogLayout = new QVBoxLayout(catalog);
    catalogLayout->addWidget(createTitle("Buchkatalog"));
    QLineEdit *search = new QLineEdit;
    search->setPlaceholderText("Titel suchen...");
    catalogTable = createTable();
    catalogLayout->addWidget(search);
    catalogLayout->addWidget(catalogTable);
    pages->addWidget(catalog);

    QObject::connect(search, &QLineEdit::textChanged, [](const QString &text) {
        for (int i = 0; i < catalogTable->rowCount(); i++) {
            bool found = catalogTable->item(i, 0)->text().contains(text, Qt::CaseInsensitive);
            catalogTable->setRowHidden(i, !found);
        }
    });

    // Seite 2: Ausleihe
    QWidget *borrow = new QWidget;
    QVBoxLayout *borrowLayout = new QVBoxLayout(borrow);
    borrowLayout->addWidget(createTitle("Ausleihe"));
    borrowTable = createTable();
    QDateEdit *date = new QDateEdit(QDate::currentDate());
    date->setDisplayFormat("dd.MM.yyyy");
    QPushButton *borrowButton = new QPushButton("Ausgewähltes Buch ausleihen");
    borrowLayout->addWidget(borrowTable);
    borrowLayout->addWidget(new QLabel("Datum der Ausleihe:"));
    borrowLayout->addWidget(date);
    borrowLayout->addWidget(borrowButton);
    pages->addWidget(borrow);

    QObject::connect(borrowButton, &QPushButton::clicked, [&window, date]() {
        int row = borrowTable->currentRow();
        if (row < 0) {
            QMessageBox::warning(&window, "Hinweis", "Bitte zuerst ein Buch auswählen.");
            return;
        }
        Date d(date->date().day(), date->date().month(), date->date().year());
        if (library.check_out_medium(row, user, d)) {
            refresh();
            QMessageBox::information(&window, "Ausleihe", "Buch ausgeliehen.");
        } else {
            QMessageBox::warning(&window, "Hinweis", "Kein Exemplar verfügbar.");
        }
    });

    // Seite 3: Rückgabe und Bewertung
    QWidget *giveBack = new QWidget;
    QVBoxLayout *returnLayout = new QVBoxLayout(giveBack);
    returnLayout->addWidget(createTitle("Rückgabe & Bewertung"));
    returnTable = createTable();
    QSpinBox *stars = new QSpinBox;
    stars->setRange(0, 5);
    QPushButton *returnButton = new QPushButton("Ausgewähltes Buch zurückgeben");
    returnLayout->addWidget(returnTable);
    returnLayout->addWidget(new QLabel("Sterne (0-5):"));
    returnLayout->addWidget(stars);
    returnLayout->addWidget(returnButton);
    pages->addWidget(giveBack);

    QObject::connect(returnButton, &QPushButton::clicked, [&window, stars]() {
        int row = returnTable->currentRow();
        if (row < 0) {
            QMessageBox::warning(&window, "Hinweis", "Bitte zuerst ein Buch auswählen.");
            return;
        }
        if (library.return_medium(row, stars->value())) {
            refresh();
            QMessageBox::information(&window, "Rückgabe", "Buch zurückgegeben.");
        } else {
            QMessageBox::warning(&window, "Hinweis", "Dieses Buch ist nicht ausgeliehen.");
        }
    });

    // Seite 4: Statistik
    QWidget *stats = new QWidget;
    QVBoxLayout *statsLayout = new QVBoxLayout(stats);
    statsLayout->addWidget(createTitle("Statistik"));
    statsTable = createTable();
    statsLayout->addWidget(statsTable);
    pages->addWidget(stats);

    QObject::connect(menu, &QListWidget::currentRowChanged, pages, &QStackedWidget::setCurrentIndex);
    menu->setCurrentRow(0);

    refresh();
    window.show();
    return app.exec();
}
