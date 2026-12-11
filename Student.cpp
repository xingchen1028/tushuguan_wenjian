#include "Student.h"
#include <iostream>
using namespace std;
//判断借书上线
Student::Student() :User() {}
Student::Student(string name, string id, int borrownum, int maxnum)
    :User(name, id, borrownum, maxnum) {
}

void Student::borrowBook(Resource& book) {
    if (getBorrownum() < getMaxnum())
    {
        User::borrowBook(book);
    }
    else
    {
        cout << "借书失败：达到学生最大借阅上限" << endl;
    }
}

void Student::returnBook(Resource& book) {
    User::returnBook(book);
}
