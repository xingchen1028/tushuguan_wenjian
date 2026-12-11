//电子资源的显示、借阅归还、文件读写实现

#include "ElecResource.h"
#include<iostream>
using namespace std;
ElecResource::ElecResource() :Resource()
{
    m_format = "";
    m_size = "";
    m_downloadnum = 0;
    m_isBorrowed = false;
}

//调用父类构造，给所有资源共有信息赋值
ElecResource::ElecResource(string title, string author, string publisher, string ISBN, string id, double price, int page, string format, string size, int downloadnum, bool isBorrowed)
    :Resource(title, author, publisher, ISBN, id, price, page)
{
    m_format = format;
    m_size = size;
    m_downloadnum = downloadnum;
    m_isBorrowed = isBorrowed;
}

//重写虚函数
void ElecResource::display() const {
    cout << "====资源信息====" << endl;
    cout << "Title: " << m_title << endl;
    cout << "Author: " << m_author << endl;
    cout << "Publisher: " << m_publisher << endl;
    cout << "ISBN: " << m_ISBN << endl;
    cout << "ID: " << m_id << endl;
    cout << "Price: " << m_price << endl;
    cout << "Pages: " << m_page << endl;
    cout << "文件格式:" << m_format << endl;
    cout << "文件大小:" << m_size << endl;
    cout << "下载次数:" << m_downloadnum << endl;
    if (m_isBorrowed)
        cout << "无 该电子资源已被借出" << endl;
    else
        cout << "有 该电子资源可借阅" << endl;
}

//电子资源和图书逻辑不同：它没有多库存，只有一个借出标记。
bool ElecResource::borrow() {
    if (!m_isBorrowed)
    {
        m_downloadnum++;
        m_isBorrowed = true;
        return true;
    }
    return false;
}
bool ElecResource::returnRe() {
    if (m_isBorrowed)
    {
        m_isBorrowed = false;
        return true;
    }
    return false;
}
void ElecResource::inputinfo() {//录入电子资源信息
    cin >> m_title >> m_author >> m_publisher >> m_ISBN >> m_id >> m_price >> m_page >> m_isBorrowed >> m_format >> m_size;
    m_downloadnum = 0;
}
void ElecResource::saveToFile(ofstream& ofs) const {
    ofs << getType() << " ";
    ofs << m_title << " " << m_author << " " << m_publisher << " " << m_ISBN << " " << m_id << " " << m_price << " " << m_page << " " << m_isBorrowed << " " << m_format << " " << m_size << " " << m_downloadnum << endl;
}
void ElecResource::loadFromFile(ifstream& ifs) {//从文件读取电子资源信息
    ifs >> m_title >> m_author >> m_publisher >> m_ISBN >> m_id >> m_price >> m_page >> m_isBorrowed >> m_format >> m_size >> m_downloadnum;
}
string ElecResource::getType() const {
    return "ElecResource";
}
