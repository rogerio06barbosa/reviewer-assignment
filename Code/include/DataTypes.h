#ifndef DA2026_PRJ1_T07_G01_DATATYPES_H
#define DA2026_PRJ1_T07_G01_DATATYPES_H

#include <string>

using namespace std;

struct Submission {
    int id;
    string title;
    string authors;
    string email;
    int primary;
    int secondary;
};

struct Reviewer {
    int id;
    string name;
    string email;
    int primary;
    int secondary;
};


#endif //DA2026_PRJ1_T07_G01_DATATYPES_H