//Book 类的 display、borrow、returnRe、文件读写等函数代码

#include "book.h"
#include <iostream>
using namespace std;
Book::Book() : Resource() {
    m_stock = 0;//无参构造函数，创建空的图书对象。
}
Book::Book(string title, string author, string publisher, string ISBN, string id, double price, int page, int stock)
    :Resource(title, author, publisher, ISBN, id, price, page)
{
    m_stock = stock;
}
int Book::getStock() { return m_stock; }//`getStock()`：获取当前库存（读库存）
void Book::setStock(int num) {//`setStock()`：修改库存
    if (num >= 0) m_stock = num;
}

//重写
void Book::display()const {
    cout << "====资源信息====" << endl;
    cout << "Title: " << m_title << endl;
    cout << "Author: " << m_author << endl;
    cout << "Publisher: " << m_publisher << endl;
    cout << "ISBN: " << m_ISBN << endl;
    cout << "ID: " << m_id << endl;
    cout << "Price: " << m_price << endl;
    cout << "Pages: " << m_page << endl;
    if (m_stock > 0)
        cout << "有 图书可借阅，库存：" << m_stock << endl;
    else
        cout << "无 图书暂无库存，不可借阅" << endl;
}
bool Book::borrow() {
    if (m_stock > 0)
    {
        m_stock--;
        return true;
    }
    return false;
}
bool Book::returnRe() {
    m_stock++;
    return true;
}

//inputinfo ()：录入图书信息
void Book::inputinfo() {
    cin >> m_title >> m_author >> m_publisher >> m_ISBN >> m_id >> m_price >> m_page >> m_stock;
}
void Book::saveToFile(ofstream& ofs) const {//保存图书到 resource.txt
    ofs << getType() << " ";
    ofs << m_title << " " << m_author << " " << m_publisher << " " << m_ISBN << " " << m_id << " " << m_price << " " << m_page << " " << m_stock << endl;
}
void Book::loadFromFile(ifstream& ifs) {//从文件读取图书信息
    ifs >> m_title >> m_author >> m_publisher >> m_ISBN >> m_id >> m_price >> m_page >> m_stock;
}
string Book::getType() const {
    return "Book";
}
