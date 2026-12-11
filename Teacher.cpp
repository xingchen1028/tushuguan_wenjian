#include "Teacher.h"
#include <iostream>
using namespace std;
//判断借书上限
Teacher::Teacher() :User() {}
Teacher::Teacher(string name, string id, int borrownum, int maxnum)
    :User(name, id, borrownum, maxnum) {
}

void Teacher::borrowBook(Resource& book) {
    if (getBorrownum() < getMaxnum())
    {
        User::borrowBook(book);
    }
    else
    {
        cout << "借阅失败：达到教师最大借阅上限" << endl;
    }
}

void Teacher::returnBook(Resource& book) {
    User::returnBook(book);
}
