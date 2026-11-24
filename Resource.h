//资源基类，定义所有资源通用属性（书名、作者、ISBN 等）和纯虚函数

#pragma once
#include <string>
#include <iostream>
#include <fstream>
using namespace std;

class Resource {
protected:
    string m_title;
    string m_author;
    string m_publisher;
    string m_ISBN;
    string m_id;
    double m_price;
    int m_page;
public:
    Resource();
    Resource(string title, string author, string publisher, string ISBN, string id, double price, int page);

    string getTitle();
    string getAuthor();
    string getPublisher();
    string getISBN();
    string getId();
    double getPrice();
    int getPage();

    void setTitle(string title);
    void setAuthor(string author);
    void setPublisher(string publisher);
    void setISBN(string ISBN);
    void setId(string id);
    void setPrice(double price);
    void setPage(int page);

    virtual void display()const = 0;
    virtual bool borrow() = 0;
    virtual bool returnRe() = 0;
    virtual void inputinfo() = 0;
    virtual void saveToFile(ofstream& ofs) const = 0;
    virtual void loadFromFile(ifstream& ifs) = 0;
    virtual string getType() const = 0;
    bool checkISBNValid();
};
