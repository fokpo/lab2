#include "NoteBook.h"
#include <iostream>
#include <stdexcept>

NoteBook::NoteBook() : records_(nullptr), count_(0) {
    std::cout << "[NoteBook] Default constructor called.\n";
}

NoteBook::NoteBook(const NoteBook& other) : records_(nullptr), count_(other.count_) {
    std::cout << "[NoteBook] Copy constructor called.\n";
    if (count_ > 0) {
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
        NOTE* newRecords = other.count_ > 0 ? new NOTE[other.count_] : nullptr;
        for (int i = 0; i < other.count_; ++i) newRecords[i] = other.records_[i];
        delete[] records_;
        records_ = newRecords;
        count_ = other.count_;
    }
    return *this;
}

int NoteBook::size() const { return count_; }

void NoteBook::checkIndex(int index) const {
    if (index < 1 || index > count_)
        throw std::out_of_range("No record exists with this number.");
}

void NoteBook::sortByName() {
    for (int i = 0; i < count_ - 1; ++i) {
        for (int j = 0; j < count_ - i - 1; ++j) {
            const bool shouldSwap =
                records_[j].getSurname() > records_[j + 1].getSurname() ||
                (records_[j].getSurname() == records_[j + 1].getSurname() &&
                    records_[j].getName() > records_[j + 1].getName());
            if (shouldSwap) {
                NOTE temp(records_[j]);
                records_[j] = records_[j + 1];
                records_[j + 1] = temp;
            }
        }
    }
}

void NoteBook::add(const NOTE& note) {
    NOTE* newRecords = new NOTE[count_ + 1];
    for (int i = 0; i < count_; ++i) newRecords[i] = records_[i];
    newRecords[count_] = note;
    delete[] records_;
    records_ = newRecords;
    ++count_;
    sortByName();
}

void NoteBook::remove(int position) {
    checkIndex(position);
    NOTE* newRecords = count_ > 1 ? new NOTE[count_ - 1] : nullptr;
    for (int oldIndex = 0, newIndex = 0; oldIndex < count_; ++oldIndex) {
        if (oldIndex != position - 1) newRecords[newIndex++] = records_[oldIndex];
    }
    delete[] records_;
    records_ = newRecords;
    --count_;
}

void NoteBook::display() const {
    if (count_ == 0) {
        std::cout << "The address book is empty.\n";
        return;
    }
    for (int i = 0; i < count_; ++i)
        std::cout << i + 1 << ". " << records_[i] << '\n';
}
