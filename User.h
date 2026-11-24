//用户基类，保存姓名、ID、已借数量、最大可借数量；声明借书、还书函数

#pragma once
#include <string>
#include "BorrowRecord.h"
using namespace std;

class User {
private:
    string m_name;
    string m_id;
    int m_borrownum;
    int m_maxnum;
   
public:
    User();
    User(string name, string id, int borrownum, int maxnum);

    string getName();
    string getId();
    int getBorrownum();
    int getMaxnum();

    void setName(string name);
    void setId(string id);
    void setBorrownum(int borrownum);
    void setMaxnum(int maxnum);

    void display();
    void displayRecords();

    virtual void borrowBook(Resource& book);
    virtual void returnBook(Resource& book);
};
