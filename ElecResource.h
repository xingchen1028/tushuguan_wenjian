//电子资源类，属性：格式、大小、下载次数、是否借出标记

#pragma once
#include "Resource.h"
class ElecResource : public Resource {
protected:
    string m_format;
    string m_size;
    int m_downloadnum;
    bool m_isBorrowed;
public:
    ElecResource();
    ElecResource(string title, string author, string publisher, string ISBN, string id, double price, int page, string format, string size, int downloadnum, bool isBorrowed);

    void display()const override;
    bool borrow() override;
    bool returnRe() override;
    void inputinfo() override;

    void saveToFile(ofstream& ofs) const override;
    void loadFromFile(ifstream& ifs) override;
    string getType() const override;
};
