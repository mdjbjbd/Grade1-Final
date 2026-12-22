#include "fileio.h"
#include<iostream>
#include <fstream>
#include <sstream>
using namespace std;

void readFile(string filename)
{
    ifstream fin(filename);
    if(!fin.is_open())
    {
        cout << "文件打开失败" << endl;
        return;
    }

    string line;

    while(getline(fin, line))
    {
        stringstream ss(line);
        
        string id;
        string isbn;
        string borrower;
        string borrowDate;
        string dueDate;
        string status;

        getline(ss,id,'|');
        getline(ss,isbn,'|');
        getline(ss,borrower,'|');
        getline(ss,borrowDate,'|');
        getline(ss,dueDate,'|');
        getline(ss,status,'|');

        cout << id << endl;
        cout << isbn << endl;
        cout << borrower << endl;
        cout << borrowDate << endl;
        cout << dueDate << endl;
        cout << status << endl;

    }
    fin.close();
}

bool loadBorrowRecords(BorrowNode*& head, string filename)
{
    ifstream fin(filename);
    if(!fin.is_open())
    {
        cout << "文件打开失败" << endl;
        return false;
    }

    string line;

    while(getline(fin, line))
    {
        stringstream ss(line);
        
        BorrowNode record{};
        
        getline(ss,record.id,'|');
        getline(ss,record.isbn,'|');
        getline(ss,record.borrower,'|');
        getline(ss,record.borrowDate,'|');
        getline(ss,record.dueDate,'|');
        
        string status;
        getline(ss, status, '|');
        if (status == "1")
        {
            record.returned = true;
        }
        else if (status == "0")
        {
            record.returned = false;
        }
        else
        {
            cout << "归还状态格式错误" << endl;
            continue;
        }
        addRecord(head, record);
    }
    fin.close();
    return true;
}

bool saveBorrowRecords(BorrowNode* head, string filename)
{
    ofstream fout (filename);

    if(!fout.is_open())
    {
        cout << "文件打开失败" << endl;
        return false;
    }

    BorrowNode* p = head;
    while(p != nullptr)
    {
        fout << p->id << '|'
             << p->isbn << '|'
             << p->borrower << '|'
             << p->borrowDate << '|'
             << p->dueDate << '|'
             << p->returned << endl;
        p = p->next;

    }
    fout.close();
    return true;
}
