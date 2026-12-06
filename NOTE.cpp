#include "NOTE.h"
#include <limits>
#include <stdexcept>

namespace {
    void validatePhone(const std::string& phone) {
        int digitCount = 0;
        for (unsigned char ch : phone) {
            if (ch >= '0' && ch <= '9') {
                ++digitCount;
            }
            else if (ch == ' ' || ch == '\t') {
                // Пробелы разрешены внутри номера и не завершают ввод.
            }
            else {
                throw std::invalid_argument("Phone number must contain digits only (spaces are allowed).");
            }
        }
        if (digitCount != 11)
            throw std::invalid_argument("Phone number must contain exactly 11 digits.");
    }

    void validateBirthday(int day, int month, int year) {
        if (year < 1900 || year > 2030)
            throw std::invalid_argument("Year of birth must be between 1900 and 2030.");
        if (month < 1 || month > 12 || day < 1 || day > 31)
            throw std::invalid_argument("Invalid date of birth.");
        static const int daysInMonth[] = { 31,28,31,30,31,30,31,31,30,31,30,31 };
        int maxDay = daysInMonth[month - 1];
        bool leap = (year % 400 == 0) || (year % 4 == 0 && year % 100 != 0);
        if (month == 2 && leap) maxDay = 29;
        if (day > maxDay) throw std::invalid_argument("The specified month does not contain this day.");
    }
}

NOTE::NOTE() : surname_(""), name_(""), phone_("") {
    birthday_[0] = 1; birthday_[1] = 1; birthday_[2] = 2000;
    std::cout << "[NOTE] Default constructor called.\n";
}

NOTE::NOTE(const std::string& surname, const std::string& name,
    const std::string& phone, int day, int month, int year)
    : surname_(surname), name_(name), phone_(phone) {
    validatePhone(phone_);
    validateBirthday(day, month, year);
    birthday_[0] = day; birthday_[1] = month; birthday_[2] = year;
    std::cout << "[NOTE] Parameterized constructor called.\n";
}

NOTE::NOTE(const NOTE& other)
    : surname_(other.surname_), name_(other.name_), phone_(other.phone_) {
    for (int i = 0; i < 3; ++i) birthday_[i] = other.birthday_[i];
    std::cout << "[NOTE] Copy constructor called.\n";
}

NOTE::~NOTE() { std::cout << "[NOTE] Destructor called for object " << surname_ << ".\n"; }

NOTE& NOTE::operator=(const NOTE& other) {
    if (this != &other) {
        surname_ = other.surname_; name_ = other.name_; phone_ = other.phone_;
        for (int i = 0; i < 3; ++i) birthday_[i] = other.birthday_[i];
    }
    return *this;
}

const std::string& NOTE::getSurname() const { return surname_; }
const std::string& NOTE::getName() const { return name_; }
const std::string& NOTE::getPhone() const { return phone_; }
int NOTE::getDay() const { return birthday_[0]; }
int NOTE::getMonth() const { return birthday_[1]; }
int NOTE::getYear() const { return birthday_[2]; }
void NOTE::setSurname(const std::string& value) {
    if (value.empty()) throw std::invalid_argument("Surname cannot be empty.");
    surname_ = value;
}
void NOTE::setName(const std::string& value) {
    if (value.empty()) throw std::invalid_argument("Name cannot be empty.");
    name_ = value;
}
void NOTE::setPhone(const std::string& value) {
    validatePhone(value);
    phone_ = value;
}
void NOTE::setBirthday(int day, int month, int year) {
    validateBirthday(day, month, year);
    birthday_[0] = day; birthday_[1] = month; birthday_[2] = year;
}

std::istream& operator>>(std::istream& in, NOTE& note) {
    std::string surname, name, phone;
    int day, month, year;
    std::cout << "Surname: "; std::getline(in >> std::ws, surname);
    std::cout << "Name: "; std::getline(in, name);
    while (true) {
        std::cout << "Phone number (exactly 11 digits; spaces are allowed): ";
        if (!std::getline(in, phone)) return in;
        try {
            validatePhone(phone);
            break;
        }
        catch (const std::exception& e) {
            std::cerr << "Input error: " << e.what() << "\nPlease enter the phone number again.\n";
        }
    }
    std::cout << "Date of birth (day month year; year 1900-2030): ";
    if (!(in >> day >> month >> year)) return in;
    try {
        NOTE temp(surname, name, phone, day, month, year);
        note = temp;
    }
    catch (const std::exception& e) {
        in.setstate(std::ios::failbit);
        std::cerr << "Input error: " << e.what() << '\n';
    }
    return in;
}

std::ostream& operator<<(std::ostream& out, const NOTE& note) {
    out << note.surname_ << " " << note.name_ << " | Phone: " << note.phone_
        << " | Date of birth: " << note.birthday_[0] << '.' << note.birthday_[1]
        << '.' << note.birthday_[2];
    return out;
}
