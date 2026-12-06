#ifndef NOTE_H
#define NOTE_H

#include <iostream>
#include <string>

class NOTE {
private:
    std::string surname_;
    std::string name_;
    std::string phone_;
    int birthday_[3]; // день, мес€ц, год

public:
    NOTE();
    NOTE(const std::string& surname, const std::string& name,
        const std::string& phone, int day, int month, int year);
    NOTE(const NOTE& other);
    ~NOTE();

    NOTE& operator=(const NOTE& other);

    const std::string& getSurname() const;
    const std::string& getName() const;
    const std::string& getPhone() const;
    int getDay() const;
    int getMonth() const;
    int getYear() const;

    void setSurname(const std::string& value);
    void setName(const std::string& value);
    void setPhone(const std::string& value);
    void setBirthday(int day, int month, int year);

    friend std::istream& operator>>(std::istream& in, NOTE& note);
    friend std::ostream& operator<<(std::ostream& out, const NOTE& note);
};

#endif
