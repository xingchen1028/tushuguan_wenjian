//基类 Resource 里面各个 get/set 函数、ISBN 校验的实现

#include "Resource.h"
#include <cctype>
Resource::Resource() {
    m_title = "";
    m_author = "";
    m_publisher = "";
    m_ISBN = "";
    m_id = "";
    m_price = 0;
    m_page = 0;
}

//Book、ElecResource 子类构造的时候，都会先调用这个父类构造。
Resource::Resource(string title, string author, string publisher, string ISBN, string id, double price, int page) {
    m_title = title;
    m_author = author;
    m_publisher = publisher;
    m_ISBN = ISBN;
    m_id = id;
    m_price = price;
    m_page = page;
}

//读取
string Resource::getTitle() { return m_title; }
string Resource::getAuthor() { return m_author; }
string Resource::getPublisher() { return m_publisher; }
string Resource::getISBN() { return m_ISBN; }
string Resource::getId() { return m_id; }
double Resource::getPrice() { return m_price; }
int Resource::getPage() { return m_page; }

//修改
void Resource::setTitle(string title) { m_title = title; }
void Resource::setAuthor(string author) { m_author = author; }
void Resource::setPublisher(string publisher) { m_publisher = publisher; }
void Resource::setISBN(string ISBN) { m_ISBN = ISBN; }
void Resource::setId(string id) { m_id = id; }
void Resource::setPrice(double price) { m_price = price; }
void Resource::setPage(int page) { m_page = page; }

//检查 ISBN 是否合法
bool Resource::checkISBNValid() {
    if (m_ISBN.size() != 13) return false;
    for (char ch : m_ISBN) {
        if (!isdigit(ch)) return false;
    }
    return true;
}
