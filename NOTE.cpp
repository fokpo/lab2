#include "NOTE.h"

#include <cctype>
#include <stdexcept>

namespace {

    // Проверка фамилии и имени: строка не должна быть пустой или состоять из пробелов.
    void validateText(const std::string& value, const std::string& fieldName) {
        if (value.empty()) {
            throw std::invalid_argument(fieldName + " cannot be empty.");
        }

        bool hasNonSpace = false;
        for (unsigned char ch : value) {
            if (!std::isspace(ch)) {
                hasNonSpace = true;
                break;
            }
        }

        if (!hasNonSpace) {
            throw std::invalid_argument(fieldName + " cannot contain only spaces.");
        }
    }

    // Телефон должен содержать ровно 11 цифр; пробелы между цифрами разрешены.
    void validatePhone(const std::string& phone) {
        int digitCount = 0;

        for (unsigned char ch : phone) {
            if (ch >= '0' && ch <= '9') {
                ++digitCount;
            }
            else if (ch == ' ' || ch == '\t') {
                // Пробелы разрешены и не учитываются в количестве цифр.
            }
            else {
                throw std::invalid_argument(
                    "Phone number must contain digits only (spaces are allowed)."
                );
            }
        }

        if (digitCount != 11) {
            throw std::invalid_argument("Phone number must contain exactly 11 digits.");
        }
    }

    // Проверка существования даты и допустимого диапазона года.
    void validateBirthday(int day, int month, int year) {
        if (year < 1900 || year > 2030) {
            throw std::invalid_argument("Year of birth must be between 1900 and 2030.");
        }

        if (month < 1 || month > 12 || day < 1 || day > 31) {
            throw std::invalid_argument("Invalid date of birth.");
        }

        static const int daysInMonth[] = {
            31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31
        };

        int maxDay = daysInMonth[month - 1];

        // Високосный год: делится на 400 или делится на 4, но не на 100.
        const bool isLeapYear =
            (year % 400 == 0) || (year % 4 == 0 && year % 100 != 0);

        if (month == 2 && isLeapYear) {
            maxDay = 29;
        }

        if (day > maxDay) {
            throw std::invalid_argument("The specified month does not contain this day.");
        }
    }

} // namespace

// Конструктор без параметров создаёт объект с начальными значениями.
NOTE::NOTE()
    : surname_(""), name_(""), phone_("") {
    birthday_[0] = 1;
    birthday_[1] = 1;
    birthday_[2] = 2000;

    std::cout << "[NOTE] Default constructor called.\n";
}

// Конструктор с параметрами сразу заполняет объект и проверяет входные данные.
NOTE::NOTE(const std::string& surname, const std::string& name,
    const std::string& phone, int day, int month, int year)
    : surname_(surname), name_(name), phone_(phone) {
    validateText(surname_, "Surname");
    validateText(name_, "Name");
    validatePhone(phone_);
    validateBirthday(day, month, year);

    birthday_[0] = day;
    birthday_[1] = month;
    birthday_[2] = year;

    std::cout << "[NOTE] Parameterized constructor called.\n";
}

// Конструктор копирования создаёт новый объект с данными существующего объекта.
NOTE::NOTE(const NOTE& other)
    : surname_(other.surname_),
    name_(other.name_),
    phone_(other.phone_) {
    for (int i = 0; i < 3; ++i) {
        birthday_[i] = other.birthday_[i];
    }

    std::cout << "[NOTE] Copy constructor called.\n";
}

// Деструктор сообщает об уничтожении объекта.
NOTE::~NOTE() {
    std::cout << "[NOTE] Destructor called for object "
        << surname_ << ".\n";
}

// Оператор присваивания копирует данные в уже существующий объект.
NOTE& NOTE::operator=(const NOTE& other) {
    if (this != &other) {
        surname_ = other.surname_;
        name_ = other.name_;
        phone_ = other.phone_;

        for (int i = 0; i < 3; ++i) {
            birthday_[i] = other.birthday_[i];
        }
    }

    return *this;
}

// Геттеры возвращают значения закрытых полей.
const std::string& NOTE::getSurname() const { return surname_; }
const std::string& NOTE::getName() const { return name_; }
const std::string& NOTE::getPhone() const { return phone_; }
int NOTE::getDay() const { return birthday_[0]; }
int NOTE::getMonth() const { return birthday_[1]; }
int NOTE::getYear() const { return birthday_[2]; }

// Сеттеры проверяют новые значения до сохранения.
void NOTE::setSurname(const std::string& value) {
    validateText(value, "Surname");
    surname_ = value;
}

void NOTE::setName(const std::string& value) {
    validateText(value, "Name");
    name_ = value;
}

void NOTE::setPhone(const std::string& value) {
    validatePhone(value);
    phone_ = value;
}

void NOTE::setBirthday(int day, int month, int year) {
    validateBirthday(day, month, year);

    birthday_[0] = day;
    birthday_[1] = month;
    birthday_[2] = year;
}

// Оператор ввода заполняет объект через консольный или другой входной поток.
std::istream& operator>>(std::istream& in, NOTE& note) {
    std::string surname;
    std::string name;
    std::string phone;
    int day = 0;
    int month = 0;
    int year = 0;

    while (true) {
        std::cout << "Surname: ";
        if (!std::getline(in >> std::ws, surname)) {
            return in;
        }

        try {
            validateText(surname, "Surname");
            break;
        }
        catch (const std::exception& e) {
            std::cout << "Input error: " << e.what() << '\n';
        }
    }

    while (true) {
        std::cout << "Name: ";
        if (!std::getline(in, name)) {
            return in;
        }

        try {
            validateText(name, "Name");
            break;
        }
        catch (const std::exception& e) {
            std::cout << "Input error: " << e.what() << '\n';
        }
    }

    while (true) {
        std::cout << "Phone number (exactly 11 digits; spaces are allowed): ";
        if (!std::getline(in, phone)) {
            return in;
        }

        try {
            validatePhone(phone);
            break;
        }
        catch (const std::exception& e) {
            std::cout << "Input error: " << e.what() << '\n';
        }
    }

    while (true) {
        std::cout << "Date of birth (day month year; year 1900-2030): ";

        if (!(in >> day >> month >> year)) {
            return in;
        }

        try {
            // Временный объект проверяет все данные до изменения основной записи.
            NOTE temp(surname, name, phone, day, month, year);
            note = temp;
            break;
        }
        catch (const std::exception& e) {
            std::cout << "Input error: " << e.what() << '\n';
            std::cout << "Please enter the date again.\n";
        }
    }

    return in;
}

// Оператор вывода формирует полную информацию об объекте.
std::ostream& operator<<(std::ostream& out, const NOTE& note) {
    out << note.surname_ << ' ' << note.name_
        << " | Phone: " << note.phone_
        << " | Date of birth: "
        << note.birthday_[0] << '.'
        << note.birthday_[1] << '.'
        << note.birthday_[2];

    return out;
}
