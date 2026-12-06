#include "NoteBook.h"
#include <iostream>
#include <limits>
#include <string>

int readInt(const std::string& prompt) {
    int value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) return value;
        std::cout << "Error: enter an integer.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

int main() {
    NoteBook book;
    int choice = -1;

    do {
        std::cout << "\n========== NOTE ADDRESS BOOK ==========\n"
            << "1. Add a record\n"
            << "2. Show all records\n"
            << "3. Delete a record\n"
            << "0. Exit\n";
        choice = readInt("Your choice: ");

        try {
            if (choice == 1) {
                NOTE note;
                std::cout << "Enter the record details.\n";
                if (!(std::cin >> note)) {
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "The record was not added due to an input error.\n";
                    continue;
                }
                book.add(note);
                std::cout << "Record added. Records are sorted by surname and first name.\n";
            }
            else if (choice == 2) {
                book.display();
            }
            else if (choice == 3) {
                if (book.size() == 0) {
                    std::cout << "The address book is empty.\n";
                    continue;
                }
                book.display();
                const int position = readInt("Record number to delete: ");
                book.remove(position);
                std::cout << "Record deleted.\n";
            }
            else if (choice != 0) {
                std::cout << "Unknown menu option.\n";
            }
        }
        catch (const std::exception& error) {
            std::cout << "Exception: " << error.what() << '\n';
        }
    } while (choice != 0);

    std::cout << "Program terminated.\n";
    return 0;
}
