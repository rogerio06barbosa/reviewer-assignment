#ifndef DA2026_PRJ1_T07_G01_DATATYPES_H
#define DA2026_PRJ1_T07_G01_DATATYPES_H

#include <string>

using namespace std;

/**
 * @brief Represents a scientific article submission.
 */
struct Submission {
    int id;           ///< Unique identifier of the submission.
    string title;     ///< Title of the submitted article.
    string authors;   ///< Names of the authors.
    string email;     ///< Contact email of the submitting author.
    int primary;      ///< Primary topic domain of the submission.
    int secondary;    ///< Secondary topic domain of the submission.
};

/**
 * @brief Represents a reviewer in the conference organization.
 */
struct Reviewer {
    int id;           ///< Unique identifier of the reviewer.
    string name;      ///< Full name of the reviewer.
    string email;     ///< Email address of the reviewer.
    int primary;      ///< Primary area of expertise.
    int secondary;    ///< Secondary area of expertise.
};

#endif //DA2026_PRJ1_T07_G01_DATATYPES_H