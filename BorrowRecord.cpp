//借阅记录的读写、get/set 函数实现

#include "BorrowRecord.h"
BorrowRecord::BorrowRecord() {
    m_userId = "";
    m_userName = "";
    m_resId = "";
    m_resTitle = "";
    m_isReturned = false;
}
BorrowRecord::BorrowRecord(string uid, string uname, string rid, string rtitle, bool ret)
{
    m_userId = uid;
    m_userName = uname;
    m_resId = rid;
    m_resTitle = rtitle;
    m_isReturned = ret;
}
string BorrowRecord::getUserId() { return m_userId; }
string BorrowRecord::getUserName() { return m_userName; }
string BorrowRecord::getResId() { return m_resId; }
string BorrowRecord::getResTitle() { return m_resTitle; }
bool BorrowRecord::isReturned() { return m_isReturned; }

void BorrowRecord::setReturned(bool b) { m_isReturned = b; }

//单条记录写入文件，Library 保存全部记录的时候，循环调用这个函数。
void BorrowRecord::saveOne(ofstream& ofs) const {
    ofs << m_userId << " " << m_userName << " " << m_resId << " " << m_resTitle << " " << m_isReturned << endl;
}
bool BorrowRecord::loadOne(ifstream& ifs) {//读取
    ifs >> m_userId >> m_userName >> m_resId >> m_resTitle >> m_isReturned;
    return ifs.good();
}
