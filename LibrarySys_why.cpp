//入口

#include <windows.h>
#include <iostream>
#include "Resource.h"
#include "book.h"
#include "User.h"
#include "Student.h"
#include "Teacher.h"
#include "ElecResource.h"
#include "Library.h"
using namespace std;

//【新增：全局当前登录用户指针】
User* loginUser = nullptr;

//【新增：登录菜单函数】
bool login(Library& lib) // 增加传参，把lib传进来
{
    cout << "\n======= 身份登录 =======" << endl;
    cout << "1. 学生登录" << endl;
    cout << "2. 教师登录" << endl;
    cout << "请选择身份：";
    int type;
    cin >> type;
    string name, id;
    cout << "请输入姓名：";
    cin >> name;
    cout << "请输入学号/工号：";
    cin >> id;

    // 从持久记录里读取这个用户已经借了几本没还
    int alreadyBorrow = lib.getUserBorrowCount(id);

    if (type == 1)
    {
        //学生：最大借阅3本
        loginUser = new Student(name, id, alreadyBorrow, 3);
        cout << " 学生登录成功！欢迎：" << name << endl;
    }
    else if (type == 2)
    {
        //教师：最大借阅5本
        loginUser = new Teacher(name, id, alreadyBorrow, 5);
        cout << " 教师登录成功！欢迎：" << name << endl;
    }
    else
    {
        cout << " 身份选择错误，登录失败！" << endl;
        return false;
    }
    return true;
}


void menu()
{
    cout << "\n====图书馆管理系统菜单====" << endl;
    cout << "1.新增图书资源" << endl;
    cout << "2.增加图书库存" << endl;
    cout << "3.查看单个资源" << endl;
    cout << "4.查看全部资源" << endl;
    cout << "5.减少图书库存" << endl;
    cout << "6.删除资源" << endl;
    cout << "7.用户借阅资源" << endl;
    cout << "8.用户归还资源" << endl;
    cout << "9.查看我的借阅记录" << endl; //【新增：查看自己借阅记录】
    cout << "0.退出系统" << endl;
    cout << "请输入选项：";
}

int main()
{
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    Library lib; //【唯一馆藏库！所有登录用户共享这套图书库存】
    lib.loadFromFile("resource.txt");
    lib.loadRecordFromFile("record.txt"); // 新增这一行！启动加载借阅记录


    if (lib.getCount() == 0)
    {
        Book* b1 = new Book("C++程序设计", "张力生", "清华大学出版社", "9787302632900", "B001", 59.9, 288 , 5);
        Book* b2 = new Book("数据结构", "蔡茂蓉", "西南大学出版社", "9787569733747", "B002", 42.8, 145 , 3);
        lib.addResource(b1);
        lib.addResource(b2);
    }

    // ==========【新增登录流程，必须先登录才能进菜单】==========
    bool loginOk = false;
    while (!loginOk)
    {
        loginOk = login(lib);

    }

    //登录成功后，打印当前用户信息
    cout << "\n------ 当前登录用户信息 ------" << endl;
    loginUser->display();

    int op;
    while (true)
    {
        menu();
        cin >> op;
        if (op == 0)
        {
            lib.saveToFile("resource.txt");
            cout << "系统退出，已自动保存馆藏数据" << endl;
            //释放登录用户
            delete loginUser;
            loginUser = nullptr;
            break;
        }
        switch (op)
        {
        case 1:
        {
            int sel;
            cout << "1 添加普通图书 2 添加电子资源：";
            cin >> sel;
            if (sel == 1)
            {
                Book* p = new Book();
                cout << "请输入图书：书名 作者 出版社 ISBN ID 价格 页数 库存" << endl;
                p->inputinfo();
                lib.addResource(p);
            }
            else if (sel == 2)
            {
                ElecResource* p = new ElecResource();
                cout << "请输入电子资源：书名 作者 出版社 ISBN ID 价格 页数 是否借出(0/1) 格式 大小" << endl;
                p->inputinfo();
                lib.addResource(p);
            }
            break;
        }
        case 2:
        {
            int idx, num;
            cout << "输入资源编号，增加数量：";
            cin >> idx >> num;
            lib.addBookStock(idx, num);
            break;
        }
        case 3:
        {
            int idx;
            cout << "输入查看资源编号：";
            cin >> idx;
            lib.showOne(idx);
            break;
        }
        case 4:
            lib.allreDisplay();
            break;
        case 5:
        {
            int idx, num;
            cout << "输入资源编号，减少数量：";
            cin >> idx >> num;
            lib.reduceBookStock(idx, num);
            break;
        }
        case 6:
        {
            int idx;
            cout << "输入要删除资源编号：";
            cin >> idx;
            lib.delResource(idx);
            break;
        }
        case 7:
        {
            if (lib.getCount() > 0)
            {
                int idx;
                cout << "输入要借阅资源编号：";
                cin >> idx;
                Resource* pr = lib.getResource(idx);
                if (pr != nullptr)
                {
                    // 先执行原来用户借阅逻辑（判断上限、库存）
                    bool borrowOk = false;
                    // 这里先保存借阅前数量
                    int oldCnt = loginUser->getBorrownum();
                    loginUser->borrowBook(*pr);
                    if (loginUser->getBorrownum() == oldCnt + 1)
                    {
                        borrowOk = true;
                    }
                    //  如果借阅成功，新增持久化记录
                    if (borrowOk)
                    {
                        BorrowRecord br(loginUser->getId(), loginUser->getName(), pr->getId(), pr->getTitle(), false);
                        lib.addBorrowRecord(br);
                        // ======【加在这里！！借书成功保存库存到resource.txt】======
                        lib.saveToFile("resource.txt");
                        cout << "借书成功！" << endl;
                    }
                    else
                    {
                        cout << "借书失败！" << endl;
                    }
                }
                else
                {
                    cout << "资源不存在！" << endl;
                }
            }
            else
            {
                cout << "没有资源可以借阅！" << endl;
            }
            break;
        }
        case 8:
        {
            if (lib.getCount() > 0)
            {
                int idx;
                cout << "输入要归还资源编号：";
                cin >> idx;
                Resource* pr = lib.getResource(idx);
                if (pr != nullptr)
                {
                    bool returnOk = false;
                    int oldCnt = loginUser->getBorrownum();
                    loginUser->returnBook(*pr);
                    if (loginUser->getBorrownum() == oldCnt - 1)
                    {
                        returnOk = true;
                    }
                    //  归还成功，标记持久化记录
                    if (returnOk)
                    {
                        lib.returnResource(loginUser->getId(), pr->getId());
                        // ======【加在这里！！还书成功保存库存到resource.txt】======
                        lib.saveToFile("resource.txt");
                        cout << "归还成功！" << endl;
                    }
                    else
                    {
                        cout << "归还失败！" << endl;
                    }
                }
                else
                {
                    cout << "资源不存在！" << endl;
                }
            }
            else
            {
                cout << "没有资源可以归还！" << endl;
            }
            break;
        }

        case 9:
        {
            cout << "\n====【本次登录内存记录】====" << endl;
            loginUser->displayRecords();
            cout << endl;
            lib.showUserBorrow(loginUser->getId());
            break;
        }

        default:
            cout << "输入错误选项！" << endl;
            break;
        }
    }
    return 0;
}
