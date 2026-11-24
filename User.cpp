//用户基类的借书、还书、display、displayRecords 实现

#include "User.h"
#include "Resource.h"
#include <iostream>
#include <string>
using namespace std;

User::User()
{
    m_name = "";
    m_id = "";
    m_borrownum = 0;
    m_maxnum = 5;
}

User::User(string name, string id, int borrownum, int maxnum)
{
    m_name = name;
    m_id = id;
    m_borrownum = borrownum;
    m_maxnum = maxnum;
}

string User::getName() { return m_name; }
string User::getId() { return m_id; }
int User::getBorrownum() { return m_borrownum; }
int User::getMaxnum() { return m_maxnum; }

void User::setName(string name) { m_name = name; }
void User::setId(string id) { m_id = id; }
void User::setBorrownum(int borrownum) { m_borrownum = borrownum; }
void User::setMaxnum(int maxnum) { m_maxnum = maxnum; }

void User::display()
{
    cout << "====用户信息====" << endl;
    cout << "Name: " << m_name << endl;
    cout << "ID: " << m_id << endl;
    cout << "Borrowed count: " << m_borrownum << endl;
    cout << "Max borrow count: " << m_maxnum << endl;
}

// 补齐基类User的borrowBook实现
void User::borrowBook(Resource& book)
{
    if (m_borrownum >= m_maxnum)
    {
        cout << "借书失败，已达到最大借书数量！" << endl;
        return;
    }
    if (book.borrow())
    {
        m_borrownum++;
        cout << "借书成功！" << endl;
    }
    else
    {
        cout << "借书失败，资源不可借！" << endl;
    }
}

// 补齐基类User的returnBook实现
void User::returnBook(Resource& book)
{
    if (m_borrownum <= 0)
    {
        cout << "还书失败，你没有借阅任何资源！" << endl;
        return;
    }
    if (book.returnRe())
    {
        m_borrownum--;
        cout << "还书成功！" << endl;
    }
    else
    {
        cout << "归还失败！" << endl;
    }
}

// 补齐displayRecords（提示：现在记录存在Library持久化数组里）
void User::displayRecords()
{
    cout << "【提示】借阅记录统一在图书馆管理，请选择菜单9查看记录" << endl;
}
