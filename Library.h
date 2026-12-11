//图书馆核心管理类。管理全部资源数组、借阅记录数组，新增资源、借书还书、文件保存加载、查看记录的函数声明

#pragma once
#include "Resource.h"
#include "BorrowRecord.h"
#include <vector>
#include <string>
#include <fstream>
using namespace std;

const int MAX_RECORD = 100;  // 最多100条借阅记录

class Library {
private:
    vector<Resource*> m_resources;
    BorrowRecord m_records[MAX_RECORD];
    int m_recordCount;
public:
    Library();
    ~Library();

    void addResource(Resource* res);
    void addBookStock(int index, int num);
    void showOne(int index);
    void allreDisplay();
    void reduceBookStock(int index, int num);
    void delResource(int index);
    void allinputre();
    int getCount();
    bool saveToFile(const string& filename);
    bool loadFromFile(const string& filename);
    Resource* getResource(int idx);

    bool addBorrowRecord(BorrowRecord br);
    bool returnResource(string userId, string resId);
    void showUserBorrow(string userId);
    void loadRecordFromFile(string filename);
    void saveRecordToFile(string filename);

    // 新增：统计用户当前未归还的数量，登录同步用
    int getUserBorrowCount(string userId);
};
