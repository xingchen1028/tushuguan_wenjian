//Library 类全部功能实现：新增资源、增减库存、删除、加载保存 resource.txt、record.txt、归还匹配记录、统计用户未还数量

#include "Library.h"
#include "book.h"
#include "ElecResource.h"
#include <iostream>
#include <fstream>
#include <string>
using namespace std;

Library::Library()
{
    m_recordCount = 0;
}

Library::~Library()//Book、ElecResource 都是 new 出来放在 m_resources 容器，程序结束时析构自动释放。
{
    for (auto p : m_resources)
    {
        if (p != nullptr)
            delete p;
    }
    m_resources.clear();
}

void Library::addResource(Resource* res)
{
    if (res != nullptr)
    {
        m_resources.push_back(res);
        cout << "资源新增成功" << endl;
    }
    else
    {
        cout << "资源为空，添加失败" << endl;
    }
}

void Library::addBookStock(int index, int num)
{
    if (index >= 0 && index < m_resources.size())
    {
        Book* pBook = dynamic_cast<Book*>(m_resources[index]);
        if (pBook != nullptr)
        {
            pBook->setStock(pBook->getStock() + num);
            cout << "库存增加成功" << endl;
        }
        else
        {
            cout << "该资源不是图书，无法增加库存！" << endl;
        }
    }
    else
    {
        cout << "下标越界！" << endl;
    }
}

//查看单个资源
void Library::showOne(int index)
{
    if (index >= 0 && index < m_resources.size() && m_resources[index])
    {
        m_resources[index]->display();
    }
    else
        cout << "资源不存在" << endl;
}


//查看所有资源
void Library::allreDisplay()
{
    cout << "\n====全部馆藏资源====" << endl;
    for (int i = 0; i < m_resources.size(); i++)
    {
        cout << "【资源" << i << "】" << endl;
        m_resources[i]->display();
    }
}

//减少图书库存：找到对应图书，先判断库存够不够，足够才扣减库存；电子资源不能调用这个函数。
void Library::reduceBookStock(int index, int num)
{
    if (index >= 0 && index < m_resources.size())
    {
        Book* pBook = dynamic_cast<Book*>(m_resources[index]);
        if (pBook != nullptr)
        {
            if (pBook->getStock() >= num)
            {
                pBook->setStock(pBook->getStock() - num);
                cout << "库存减少成功" << endl;
            }
            else
            {
                cout << "库存不足！" << endl;
            }
        }
        else
        {
            cout << "该资源不是图书" << endl;
        }
    }
}

void Library::delResource(int index)
{
    if (index >= 0 && index < m_resources.size() && m_resources[index])
    {
        delete m_resources[index];
        m_resources.erase(m_resources.begin() + index);
        cout << "资源删除成功" << endl;
    }
    else
    {
        cout << "删除失败，下标错误" << endl;
    }
}

void Library::allinputre()
{
    for (auto p : m_resources)
    {
        p->inputinfo();
    }
}

int Library::getCount()
{
    return static_cast<int>(m_resources.size());
}

////保存资源到文件（resource.txt）
bool Library::saveToFile(const string& filename)
{
    ofstream ofs(filename);
    if (!ofs.is_open())
    {
        cout << "打开保存文件失败！" << endl;
        return false;
    }
    ofs << m_resources.size() << endl;
    for (auto p : m_resources)
    {
        p->saveToFile(ofs);
    }
    ofs.close();
    cout << "全部资源保存成功！" << endl;
    return true;
}

//读取文件
bool Library::loadFromFile(const string& filename)
{
    ifstream ifs(filename);
    if (!ifs.is_open())
    {
        cout << "文件不存在，跳过加载（首次运行）" << endl;
        return false;
    }
    int cnt;
    ifs >> cnt;
    string type;
    for (int i = 0; i < cnt; i++)
    {
        ifs >> type;
        Resource* p = nullptr;
        if (type == "Book")
        {
            p = new Book();
        }
        else if (type == "ElecResource")
        {
            p = new ElecResource();
        }
        if (p != nullptr)
        {
            p->loadFromFile(ifs);
            m_resources.push_back(p);
        }
    }
    ifs.close();
    cout << "从文件加载资源成功！" << endl;
    return true;
}

Resource* Library::getResource(int idx)
{
    if (idx >= 0 && idx < m_resources.size())
        return m_resources[idx];
    return nullptr;
}


//新增借阅记录：判断记录有没有达到上限，存入数组，存入之后立刻调用保存函数写到 record.txt。
bool Library::addBorrowRecord(BorrowRecord br)
{
    if (m_recordCount >= MAX_RECORD)
    {
        cout << "借阅记录已满！" << endl;
        return false;
    }
    m_records[m_recordCount++] = br;
    saveRecordToFile("record.txt");
    return true;
}
bool Library::returnResource(string userId, string resId)//归还时匹配借阅记录
{
    for (int i = 0; i < m_recordCount; i++)
    {
        if (m_records[i].getUserId() == userId && m_records[i].getResId() == resId && !m_records[i].isReturned())
        {
            m_records[i].setReturned(true);
            saveRecordToFile("record.txt");
            return true;
        }
    }
    return false;
}


//查看某个用户的未归还记录
void Library::showUserBorrow(string userId)
{
    cout << "====【持久化借阅记录】====" << endl;
    bool has = false;
    for (int i = 0; i < m_recordCount; i++)
    {
        if (m_records[i].getUserId() == userId && !m_records[i].isReturned())
        {
            has = true;
            cout << "资源ID：" << m_records[i].getResId() << " 书名：" << m_records[i].getResTitle() << endl;
        }
    }
    if (!has)
    {
        cout << "暂无借阅图书" << endl;
    }
}

//加载借阅记录文件（record.txt）
void Library::loadRecordFromFile(string filename)
{
    ifstream ifs(filename);
    m_recordCount = 0;
    BorrowRecord tmp;
    while (tmp.loadOne(ifs))
    {
        if (m_recordCount < MAX_RECORD)
        {
            m_records[m_recordCount++] = tmp;
        }
    }
    ifs.close();
}

//保存借阅记录
void Library::saveRecordToFile(string filename)
{
    ofstream ofs(filename);
    for (int i = 0; i < m_recordCount; i++)
    {
        m_records[i].saveOne(ofs);
    }
    ofs.close();
}

// =====新增函数：统计用户未归还数量=====
int Library::getUserBorrowCount(string userId)
{
    int cnt = 0;
    for (int i = 0; i < m_recordCount; i++)
    {
        if (m_records[i].getUserId() == userId && !m_records[i].isReturned())
        {
            cnt++;
        }
    }
    return cnt;
}
