#include <iostream>
#include <sstream>
#include <fstream>
#include <string>
#include <stdexcept>
#include <vector>
#include <limits>
using namespace std;


int Main_Menu() {
    int menu;
    cout << "\n======== Library Management ========\n";
    cout << "1) Show all of Books\n";
    cout << "2) Add new Book\n";
    cout << "3) Search Book\n";
    cout << "4) Book count\n";
    cout << "5) Delete book\n";
    cout << "6) Update book\n";
    cout << "7) Close the program\n";
    cout << "=======================================\n";

    try {
        cout << "Choose (1-7) : ";
        if(!(cin >> menu)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            throw invalid_argument("Input must be a number.\n");
        }

        if(menu < 1 || menu > 7) {
            throw out_of_range("Please choose number 1 until 7.\n");
        }

        return menu;
    } catch (const invalid_argument& e) {
        cerr << "Error : " << e.what() << endl;
        return Main_Menu();
    } catch(const out_of_range& e) {
        cerr << "Error : " << e.what() << endl;
        return Main_Menu();
    }
}

int menuDelete() {
    int menu;
    cout << "-------- Delete Menu --------\n";
    cout << "1) Delete All Books\n";
    cout << "2) Select spesific Books\n";
    cout << "3) Close the program\n";
    cout << "-----------------------------\n";
    
    try {
        cout << "Choose (1-3) : ";
        if(!(cin >> menu)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            throw invalid_argument("Input must be a number.\n");
        }

        if(menu < 1 || menu > 3) {
            throw out_of_range("Please choose number 1 until 3.\n");
        }

        return menu;
    } catch (const invalid_argument& e) {
        cerr << "Error : " << e.what() << endl;
        return menuDelete();
    } catch(const out_of_range& e) {
        cerr << "Error : " << e.what() << endl;
        return menuDelete();
    }
}

int menuAdd() {
    int menu;
    cout << "-------- Add Menu --------\n";
    cout << "1) Add new Books\n";
    cout << "2) Close the program\n";
    cout << "-----------------------------\n";
    
    try {
        cout << "Choose (1-2) : ";
        if(!(cin >> menu)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            throw invalid_argument("Input must be a number.\n");
        }

        if(menu < 1 || menu > 2) {
            throw out_of_range("Please choose number 1 until 3.\n");
        }

        return menu;
    } catch (const invalid_argument& e) {
        cerr << "Error : " << e.what() << endl;
        return menuAdd();
    } catch(const out_of_range& e) {
        cerr << "Error : " << e.what() << endl;
        return menuAdd();
    }
}

void showAllBook() {
    ifstream file("Manajemen_perpus_p13.csv");
    if(!file) {
        cout << "File is not available\n";
        return;
    }

    string row;
    cout << "-------- Database Library --------\n";
    while(getline(file, row)) {
        istringstream iss(row);
        string title, author, year, ISBN;
        getline(iss, title, ',');
        getline(iss, author, ',');
        getline(iss, year, ',');
        getline(iss, ISBN, ',');

        cout << "Title : " << title << endl;
        cout << "Author : " << author << endl;
        cout << "Year : " << year << endl;
        cout << "ISBN : " << ISBN << endl;
        cout << "---------------------------------\n";
    }
    file.close();
}

void addBook() {
    ofstream file ("Manajemen_perpus_p13.csv", ios::app);
    if(!file) {
        cout << "File is not available\n";
        return;
    }

    string title, author, year, ISBN;
    cout << "\n-------- ADD Book --------\n";
    cin.ignore();
    cout << "Input Title : ";
    getline(cin, title);
    cout << "Input name of author : ";
    getline(cin, author);
    cout << "Year of Publication : ";
    getline(cin, year);
    cout << "Enter the ISBN number : ";
    getline(cin, ISBN);

    file << title << "," << author << "," << year << "," << ISBN << endl;
    file.close();

    cout << "Data was added\n";
}

//serach with title or ISBN
void search_book() {
    ifstream file("Manajemen_perpus_p13.csv");
    if(!file) {
        cout << "File is not available\n";
        return;
    }

    string searchtile;
    cin.ignore();
    cout << "Input keyword : ";
    getline(cin, searchtile);

    string row;
    bool find = false;

    while(getline(file, row)) {
        istringstream iss(row);
        string title, author, year, isbn;
        getline(iss, title, ',');
        getline(iss, author, ',');
        getline(iss, year, ',');
        getline(iss, isbn);

        if(title == searchtile) {
            cout << "Book has been found : " << title << endl;
            cout << "Author : " << author << endl;
            cout << "Publication year : " << year << endl;
            cout << "ISBN number : " << isbn << endl;
            cout << "-----------------------------------\n";

            find = true;
            break;
        }
    }
    if(!find) {
        cout << "Book was not found\n";
    }

    file.close();
}

void countBookYear() {
    ifstream file ("Manajemen_perpus_p13.csv");
    if(!file) {
        cout << "Cannot open this file\n";
        return;
    }
    string yearTarget;
    cout << "Enter publication year : ";
    getline(cin, yearTarget);

    int total = 0;
    string row;
    while(getline(file, row)) {
        istringstream iss(row);
        string title, author, year, isbn;
        getline(iss, title, ',');
        getline(iss, author, ',');
        getline(iss, year, ',');
        getline(iss, isbn);
        if(year == yearTarget) {
            total++;
        }
    }
    file.close();
    cout << "Amount book from " << yearTarget << " is " << total << endl;
}

void deleteAllBook() {
    ofstream file("Manajemen_perpus_p13.csv", ios::trunc);  //trunc untuk kosongkan si file
    if(!file) {
        cout << "This file cannot be open.\n";
        return;
    }
    file.close();

    cout << "All data in this file successfully deleted\n";
}

void deleteRow() {
    ifstream file("Manajemen_perpus_p13.csv");
    if(!file) {
        cout << "Cannot open this file\n";
        return;
    }

    string line_title;

    cout << "Title to be deleted : ";
    getline(cin, line_title);

    vector<string> titles;
    string row;
    bool find = false;

    
    while(getline(file, row)) {
        //ambil judul dari baris
        size_t pos = row.find(',');
        string title = (pos != string::npos) ? row.substr(0, pos) : row;

        if(title != line_title) {
            titles.push_back(row);  //simpan baris yang tidak dihapus
        } else {
            find = true;    //tandain baris ketemu dan delete
        }
    }
    file.close();

    if(!find) {
        cout << "Book with title \"" << line_title << "\" not found\n";

        return;
    }   

    //tulis ulang file dengan data sisanya
    ofstream outfile("Manajemen_perpus_p13.csv");
    if(!outfile) {
        cout << "Cannot open this file\n";
        return;
    }

    for(const string& line : titles) {
        outfile << line << endl;
    }
    outfile.close();

    cout << "Book with title : " << line_title << " has been deleted\n";
}


void updateBook() {
    ifstream file("Manajemen_perpus_p13.csv");
    if(!file) {
        cout << "This file not available\n";
        return;
    }

    string targetTitle;
    cin.ignore();
    cout << "Enter title of the book to update : ";
    getline(cin, targetTitle);

    vector<string> lines;
    string row;
    bool find = false;

    while(getline(file, row)) {
        size_t pos = row.find(',');
        string title = (pos != string::npos) ? row.substr(0, pos) : row;

        if(title == targetTitle) {
            find = true;

            //add data baru
            string newTitle, newAuthor, newYear, newisbn;
            cout << "New Title : ";
            getline(cin, newTitle);
            cout << "New Author : ";
            getline(cin, newAuthor);
            cout << "New year publication : ";
            getline(cin, newYear);
            cout << "New ISBN number : ";
            getline(cin, newisbn);

            string newRow = newTitle + "," + newAuthor + "," + newYear + "," + newisbn;
            lines.push_back(newRow);
        } else {
            lines.push_back(row);
        }
    }

    file.close();

    if(!find) {
        cout << "Book not found\n";
        return;
    }

    //rewrite file
    ofstream outFile("Manajemen_perpus_p13.csv");
    if(!outFile) {
        cout << "Failed to open this file\n";
        return;
    }
    for(const string& line : lines) {
        outFile << line << endl;
    }
    outFile.close();

    cout << "Update was successfully\n";
}

inline void greet() {
    cout << "Welcome to Database Library\n";
    cout << "You can choose the menu below\n";
}
inline void thanks() {
    cout << "Thank you for using our program\n";
    cout << "Hopefully this program can easly to use it\n";
} 

int main() {
    int menu;
    greet();
    cout << endl;

    do {
        menu = Main_Menu();
        switch(menu) {
            case 1 :
                showAllBook();
            break;
            case 2 :
                int menuadd;
                do {
                    menuadd = menuAdd();
                    switch(menuadd) {
                        case 1 :
                            addBook();
                        break;

                        case 2 :
                            cout << "Close add program\n";
                    }
                } while(menuadd != 2);
            break;
            case 3 :
                search_book();
            break;
            case 4 :
                countBookYear();
            break;
            case 5 :
                int menudel;
                do {
                    menudel = menuDelete();
                    switch(menudel) {
                        case 1 :
                            deleteAllBook();
                        break;

                        case 2 :
                            deleteRow();
                        break;

                        case 3 :
                            cout << "Close delete program\n";
                        break;

                        default :
                            cout << "Invalid Argument\n";
                        break;
                        }
                } while(menudel  != 3);
            break;

            case 6 :
                    updateBook();
            break;
            case 7 :
                thanks();
            break;
            default :
                cout << "Invalid input\n";
            break;
        }
    } while(menu != 7);

    return 0;
}