#include "fileio.h"
#include<iostream>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <stdexcept>
using namespace std;

static bool validText(const string& s)
{
    return s.find_first_not_of(" \t\r\n") != string::npos &&
           s.find_first_of("|\r\n") == string::npos;
}

static bool parseCount(const string& s, int& value)
{
    if (s.empty() || s.find_first_not_of("0123456789") != string::npos)
        return false;
    try
    {
        value = stoi(s);
        return true;
    }
    catch (const out_of_range&)
    {
        return false;
    }
}

static bool validDate(const string& s)
{
    if (s.size() != 10 || s[4] != '-' || s[7] != '-')
        return false;
    int year, month, day;
    if (!parseCount(s.substr(0, 4), year) || year == 0 ||
        !parseCount(s.substr(5, 2), month) || month < 1 || month > 12 ||
        !parseCount(s.substr(8, 2), day))
        return false;
    int days[] = {0,31,28,31,30,31,30,31,31,30,31,30,31};
    if (year % 400 == 0 || (year % 4 == 0 && year % 100 != 0))
        days[2] = 29;
    return day >= 1 && day <= days[month];
}

static string checkRecord(const BorrowNode& r)
{
    if (!validText(r.id) || !validText(r.isbn) || !validText(r.borrower))
        return "记录号、书号或借书人为空或含非法字符";
    if (!validDate(r.borrowDate) || !validDate(r.dueDate))
        return "日期无效，请使用 YYYY-MM-DD";
    if (r.dueDate < r.borrowDate)
        return "应还日期早于借出日期";
    return "";
}

static string checkBook(const BookNode& b)
{
    if (!validText(b.isbn) || !validText(b.title) || !validText(b.author) ||
        !validText(b.press) || !validText(b.category))
        return "图书文本字段为空或含非法字符";
    if (b.total < 0 || b.available < 0 || b.borrowCount < 0)
        return "数量不能为负数";
    if (b.available > b.total)
        return "在架数量超过馆藏总数";
    return "";
}

static void reportError(const string& filename, int number, const string& reason)
{
    cerr << filename << " 第 " << number << " 行：" << reason << '\n';
}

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

    BorrowNode* pending = nullptr;
    int number = 0;
    bool success = true;
    string line;

    while(getline(fin, line))
    {
        ++number;
        stringstream ss(line);
        
        BorrowNode record{};
        
        getline(ss,record.id,'|');
        getline(ss,record.isbn,'|');
        getline(ss,record.borrower,'|');
        getline(ss,record.borrowDate,'|');
        getline(ss,record.dueDate,'|');
        
        string status;
        getline(ss, status, '|');
        string error = checkRecord(record);
        if (count(line.begin(), line.end(), '|') != 5)
            error = "借阅记录应有 6 个字段";
        else if (status != "0" && status != "1")
            error = "归还状态只能为 0 或 1";
        else if (findRecord(pending, record.id))
            error = "记录号重复 " + record.id;
        if (!error.empty())
        {
            reportError(filename, number, error);
            success = false;
            continue;
        }
        record.returned = (status == "1");
        addRecord(pending, record);
    }
    if (fin.bad() || !fin.eof())
    {
        cerr << filename << " 读取失败\n";
        success = false;
    }
    if (!success)
    {
        clearList(pending);
        return false;
    }
    clearList(head);
    head = pending;
    fin.close();
    return true;
}

bool saveBorrowRecords(BorrowNode* head, string filename)
{
    int number = 0;
    for (BorrowNode* q = head; q; q = q->next)
    {
        ++number;
        string error = checkRecord(*q);
        if (findRecord(head, q->id) != q)
            error = "记录号重复 " + q->id;
        if (!error.empty())
        {
            reportError(filename, number, error);
            return false;
        }
    }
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

    BookNode* pending = nullptr;
    bool success = true;
    int number = 0;
    string line;

    while(getline(fin, line))
    {
        ++number;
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

        string error;
        if (count(line.begin(), line.end(), '|') != 7)
            error = "图书应有 8 个字段";
        else if (!parseCount(total, book.total) ||
                 !parseCount(available, book.available) ||
                 !parseCount(borrowcount, book.borrowCount))
            error = "馆藏、在架和借阅次数必须是 int 范围内的非负整数";
        else if (findBookByIsbn(pending, book.isbn))
            error = "书号重复 " + book.isbn;
        else
            error = checkBook(book);
        if (!error.empty())
        {
            reportError(filename, number, error);
            success = false;
            continue;
        }
        addBook(pending, book);

    }
    if (fin.bad() || !fin.eof())
    {
        cerr << filename << " 读取失败\n";
        success = false;
    }
    if (!success)
    {
        clearBookList(pending);
        return false;
    }
    clearBookList(head);
    head = pending;
    fin.close();
    return true;
}

bool saveBooks(BookNode* head, string filename)
{
    int number = 0;
    for (BookNode* q = head; q; q = q->next)
    {
        ++number;
        string error = checkBook(*q);
        if (findBookByIsbn(head, q->isbn) != q)
            error = "书号重复 " + q->isbn;
        if (!error.empty())
        {
            reportError(filename, number, error);
            return false;
        }
    }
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
