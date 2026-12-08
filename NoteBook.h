#ifndef NOTEBOOK_H
#define NOTEBOOK_H
#include "NOTE.h"

class NoteBook {
private:
    NOTE* records_;
    int count_;
    void checkIndex(int index) const;
public:
    NoteBook();
    NoteBook(const NoteBook& other);
    ~NoteBook();
    NoteBook& operator=(const NoteBook& other);
    int size() const;
    NOTE& at(int index);
    void add(const NOTE& note, int position);
    void remove(int position);
    void edit(int position, const NOTE& note);
    void display() const;
    void showMonth(int month) const;
};
#endif
