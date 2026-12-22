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
    
    if (!fout)
    {
        cout << "文件写入失败" << endl;
        return false;
    }

    return true;
}

bool loadBooks(BookNode*& head, string filename)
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
        
        BookNode book{};
        
        getline(ss,book.isbn,'|');
        getline(ss,book.title,'|');
        getline(ss,book.author,'|');
        getline(ss,book.press,'|');
        getline(ss,book.category,'|');
        
        string total, available, borrowcount;

        getline(ss, total, '|');
        getline(ss, available, '|');
        getline(ss, borrowcount, '|');

        book.total = stoi(total);
        book.available = stoi(available);
        book.borrowCount = stoi(borrowcount);

        addBook(head, book);

    }    
    fin.close();
    return true;
}

bool saveBooks(BookNode* head, string filename)
{
    ofstream fout (filename);

    if(!fout.is_open())
    {
        cout << "文件打开失败" << endl;
        return false;
    }

    BookNode* p = head;
    while(p != nullptr)
    {
        fout << p->isbn << '|'
             << p->title << '|'
             << p->author << '|'
             << p->press<< '|'
             << p->category << '|'
             << p->total << '|'
             << p->available << '|'
             << p->borrowCount << endl;
        p = p->next;

    }
    fout.close();
    
    if (!fout)
    {
        cout << "文件写入失败" << endl;
        return false;
    }

    return true;
}