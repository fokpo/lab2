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
        std::cout << "\n==========MENU NOTE ==========\n"
            << "1. add note\n2. show all notes\n"
            << "3. edit the note\n4. Delete the note\n"
            << "5. Show people by birth month\n0. Exit\n";
        choice = readInt("Your choice: ");
        try {
            if (choice == 1) {
                NOTE note;
                std::cout << "Enter the new record details.\n";
                if (!(std::cin >> note)) {
                    std::cin.clear(); std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "The record was not added due to an input error.\n"; continue;
                }
                int pos = readInt("Insertion position (1 - " + std::to_string(book.size() + 1) + "): ");
                book.add(note, pos);
                std::cout << "Record added. The list has been automatically sorted by surname and first name.\n";
            }
            else if (choice == 2) book.display();
            else if (choice == 3) {
                if (!book.size()) { std::cout << "The address book is empty.\n"; continue; }
                book.display();
                int pos = readInt("Record number to edit: ");
                NOTE replacement;
                std::cout << "Enter the updated record details.\n";
                if (!(std::cin >> replacement)) {
                    std::cin.clear(); std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "Changes were not saved.\n"; continue;
                }
                book.edit(pos, replacement);
                std::cout << "Record updated; sorting order has been refreshed.\n";
            }
            else if (choice == 4) {
                book.display();
                int pos = readInt("Record number to delete: ");
                book.remove(pos);
                std::cout << "Record deleted.\n";
            }
            else if (choice == 5) {
                int month = readInt("Enter the month number (1-12): ");
                book.showMonth(month);
            }
            else if (choice != 0) std::cout << "Unknown menu option.\n";
        }
        catch (const std::exception& e) { std::cout << "Exception: " << e.what() << '\n'; }
    } while (choice != 0);
    std::cout << "Program terminated.\n";
    return 0;
}
