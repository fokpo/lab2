#include "NoteBook.h"
#include <iostream>
#include <stdexcept>
#include <string>

NoteBook::NoteBook() : records_(nullptr), count_(0) {
    std::cout << "[NoteBook] Default constructor called.\n";
}
NoteBook::NoteBook(const NoteBook& other) : records_(nullptr), count_(other.count_) {
    std::cout << "[NoteBook] Copy constructor called.\n";
    if (count_) {
        records_ = new NOTE[count_];
        for (int i = 0; i < count_; ++i) records_[i] = other.records_[i];
    }
}
NoteBook::~NoteBook() {
    std::cout << "[NoteBook] Destructor called.\n";
    delete[] records_;
}
NoteBook& NoteBook::operator=(const NoteBook& other) {
    if (this != &other) {
        NOTE* fresh = other.count_ ? new NOTE[other.count_] : nullptr;
        for (int i = 0; i < other.count_; ++i) fresh[i] = other.records_[i];
        delete[] records_;
        records_ = fresh;
        count_ = other.count_;
    }
    return *this;
}
int NoteBook::size() const { return count_; }
void NoteBook::checkIndex(int index) const {
    if (index < 1 || index > count_) throw std::out_of_range("No record exists with this number.");
}
NOTE& NoteBook::at(int index) { checkIndex(index); return records_[index - 1]; }

void NoteBook::add(const NOTE& note, int position) {
    if (position < 1 || position > count_ + 1)
        throw std::out_of_range("Invalid insertion position.");
    NOTE* fresh = new NOTE[count_ + 1];
    for (int i = 0; i < position - 1; ++i) fresh[i] = records_[i];
    fresh[position - 1] = note;
    for (int i = position; i < count_ + 1; ++i) fresh[i] = records_[i - 1];
    delete[] records_;
    records_ = fresh;
    ++count_;
    for (int i = 0; i < count_ - 1; ++i)
        for (int j = 0; j < count_ - i - 1; ++j) {
            bool swapNeeded = records_[j].getSurname() > records_[j + 1].getSurname() ||
                (records_[j].getSurname() == records_[j + 1].getSurname() &&
                    records_[j].getName() > records_[j + 1].getName());
            if (swapNeeded) { NOTE temp(records_[j]); records_[j] = records_[j + 1]; records_[j + 1] = temp; }
        }
}
void NoteBook::edit(int position, const NOTE& note) {
    checkIndex(position);
    records_[position - 1] = note;
    for (int i = 0; i < count_ - 1; ++i)
        for (int j = 0; j < count_ - i - 1; ++j) {
            bool swapNeeded = records_[j].getSurname() > records_[j + 1].getSurname() ||
                (records_[j].getSurname() == records_[j + 1].getSurname() &&
                    records_[j].getName() > records_[j + 1].getName());
            if (swapNeeded) { NOTE temp(records_[j]); records_[j] = records_[j + 1]; records_[j + 1] = temp; }
        }
}
void NoteBook::remove(int position) {
    checkIndex(position);
    NOTE* fresh = count_ > 1 ? new NOTE[count_ - 1] : nullptr;
    for (int old = 0, dest = 0; old < count_; ++old)
        if (old != position - 1) fresh[dest++] = records_[old];
    delete[] records_; records_ = fresh; --count_;
}
void NoteBook::display() const {
    if (!count_) { std::cout << "The address book is empty.\n"; return; }
    for (int i = 0; i < count_; ++i) std::cout << i + 1 << ". " << records_[i] << '\n';
}
void NoteBook::showMonth(int month) const {
    if (month < 1 || month > 12) throw std::invalid_argument("Month must be between 1 and 12.");
    bool found = false;
    for (int i = 0; i < count_; ++i) if (records_[i].getMonth() == month) {
        std::cout << records_[i] << '\n'; found = true;
    }
    if (!found) std::cout << "No people were born in this month.\n";
}
