//图书类，多了库存 m_stock，借书还书、文件读写、显示的函数声明

#pragma once
#include "Resource.h"
class Book : public Resource {
protected:
    int m_stock;
public:
    Book();
    Book(string title, string author, string publisher, string ISBN, string id, double price, int page, int stock);

    int getStock();
    void setStock(int num);

    void display()const override;
    bool borrow() override;
    bool returnRe() override;
    void inputinfo() override;

    void saveToFile(ofstream& ofs) const override;
    void loadFromFile(ifstream& ifs) override;
    string getType() const override;
};
