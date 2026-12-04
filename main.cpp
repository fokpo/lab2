#include "NOTE.h"

#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>


int readInt(const std::string& prompt) {
    int value;

    while (true) {
        std::cout << prompt;

        if (std::cin >> value) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }

        if (std::cin.eof()) {
            throw std::runtime_error("Input stream was closed.");
        }

        std::cout << "Error: please enter an integer.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}


int main() {
    NOTE note;
    bool hasRecord = false;
    int choice = -1;

    do {
        std::cout << "\n========== NOTE CLASS TEST MENU ==========\n"
            << "1. Enter a record\n"
            << "2. Display the current record\n"
            << "3. Test getters\n"
            << "4. Test setters\n"
            << "5. Create and display a copy\n"
            << "0. Exit\n";

        try {
            choice = readInt("Your choice: ");

            switch (choice) {
            case 1:
                std::cout << "\nEnter record data:\n";
                if (std::cin >> note) {
                    hasRecord = true;
                    std::cout << "Record was entered successfully.\n";
                }
                else {
                    if (std::cin.eof()) {
                        choice = 0;
                        break;
                    }

                    std::cin.clear();
                    std::cin.ignore(
                        std::numeric_limits<std::streamsize>::max(), '\n'
                    );
                    std::cout << "Record was not changed because of an input error.\n";
                }
                break;

            case 2:
                if (hasRecord) {
                    std::cout << "\nCurrent record:\n" << note << '\n';
                }
                else {
                    std::cout << "No record has been entered yet.\n";
                }
                break;

            case 3:
                if (hasRecord) {
                    std::cout << "Surname: " << note.getSurname() << '\n'
                        << "Name: " << note.getName() << '\n'
                        << "Phone: " << note.getPhone() << '\n'
                        << "Day: " << note.getDay() << '\n'
                        << "Month: " << note.getMonth() << '\n'
                        << "Year: " << note.getYear() << '\n';
                }
                else {
                    std::cout << "Enter a record first.\n";
                }
                break;

            case 4:
                if (!hasRecord) {
                    std::cout << "Enter a record first.\n";
                    break;
                }

                try {
                    std::string newSurname;
                    std::cout << "New surname: ";
                    std::getline(std::cin, newSurname);
                    note.setSurname(newSurname);

                    std::string newName;
                    std::cout << "New name: ";
                    std::getline(std::cin, newName);
                    note.setName(newName);

                    std::string newPhone;
                    std::cout << "New phone (exactly 11 digits): ";
                    std::getline(std::cin, newPhone);
                    note.setPhone(newPhone);

                    int day = readInt("New birthday day: ");
                    int month = readInt("New birthday month: ");
                    int year = readInt("New birthday year: ");
                    note.setBirthday(day, month, year);

                    std::cout << "Record was updated.\n";
                }
                catch (const std::exception& e) {
                    std::cout << "Update error: " << e.what() << '\n';
                    std::cout << "Some earlier fields may already have been changed.\n";
                }
                break;

            case 5:
                if (hasRecord) {
                    NOTE copy(note);
                    std::cout << "Copied record:\n" << copy << '\n';
                }
                else {
                    std::cout << "Enter a record first.\n";
                }
                break;

            case 0:
                std::cout << "Exiting the test program.\n";
                break;

            default:
                std::cout << "Unknown menu option. Try again.\n";
                break;
            }
        }
        catch (const std::exception& e) {
            std::cout << "Program error: " << e.what() << '\n';
            choice = 0;
        }

    } while (choice != 0);

    return 0;
}
