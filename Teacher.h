#pragma once
#include "User.h"
#include "Resource.h"
class Teacher : public User {
public:
    Teacher();
    Teacher(string name, string id, int borrownum, int maxnum);

    void borrowBook(Resource& book)override;
    void returnBook(Resource& book)override;
};
