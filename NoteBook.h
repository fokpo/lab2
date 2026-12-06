#ifndef NOTEBOOK_H
#define NOTEBOOK_H

#include "NOTE.h"

class NoteBook {
private:
    NOTE* records_;
    int count_;

    void sortByName();
    void checkIndex(int index) const;

public:
    NoteBook();
    NoteBook(const NoteBook& other);
    ~NoteBook();
    NoteBook& operator=(const NoteBook& other);

    int size() const;
    void add(const NOTE& note);
    void remove(int position);
    void display() const;
};

#endif
