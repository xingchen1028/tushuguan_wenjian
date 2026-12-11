//借阅资源类，保存：用户 ID、姓名、资源 ID、书名、是否归还

#pragma once
#include "Resource.h"
#include <string>
#include <fstream>
using namespace std;

class BorrowRecord {
private:
    string m_userId;    // 用户学号/ID（用来区分不同人）
    string m_userName;
    string m_resId;     // 资源ID（B001这种）
    string m_resTitle;
    bool m_isReturned;  // 是否归还 false=未还，true=已还
public:
    BorrowRecord();
    BorrowRecord(string uid, string uname, string rid, string rtitle, bool ret = false);

    // get
    string getUserId();
    string getUserName();
    string getResId();
    string getResTitle();
    bool isReturned();

    // set
    void setReturned(bool b);

    // 单条记录读写
    void saveOne(ofstream& ofs) const;
    bool loadOne(ifstream& ifs);
};
