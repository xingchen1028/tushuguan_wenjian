#pragma once
#include "User.h"
#include "Resource.h"
class Student : public User {
public:
    Student();
    Student(string name, string id, int borrownum, int maxnum);

    void borrowBook(Resource& book)override;
    void returnBook(Resource& book)override;
};
