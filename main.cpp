// 图书借阅信息管理系统 —— 主控模块
// 负责数据加载、菜单交互、借还业务联动与退出保存
#include <iostream>
#include <string>
#include "booklist.h"
#include "borrowlist.h"
#include "fileio.h"
#include "query.h"
using namespace std;

const string BOOK_FILE = "data/books.txt";
const string BORROW_FILE = "data/borrow.txt";

// 读取一个非负整数，输入非法时提示重输；读取失败返回 -1
int readInt(const string& prompt)
{
    string s;
    while (true)
    {
        cout << prompt;
        if (!(cin >> s)) return -1;
        bool ok = true;
        for (int i = 0; i < (int)s.length(); i++)
        {
            if (s[i] < '0' || s[i] > '9')
            {
                ok = false;
                break;
            }
        }
        if (!ok)
        {
            cout << "输入无效，请输入非负整数。" << endl;
            continue;
        }
        int value = 0;
        for (int i = 0; i < (int)s.length(); i++)
        {
            value = value * 10 + (s[i] - '0');
        }
        return value;
    }
}

// 生成下一个借阅记录号，格式如 R005
string makeRecordId(BorrowNode* head)
{
    int maxNo = 0;
    BorrowNode* p = head;
    while (p != NULL)
    {
        int no = 0;
        for (int i = 1; i < (int)p->id.length(); i++)
        {
            no = no * 10 + (p->id[i] - '0');
        }
        if (no > maxNo) maxNo = no;
        p = p->next;
    }
    int nextNo = maxNo + 1;
    string digits = "";
    if (nextNo == 0)
    {
        digits = "0";
    }
    while (nextNo > 0)
    {
        digits = char('0' + nextNo % 10) + digits;
        nextNo /= 10;
    }
    while (digits.length() < 3)
    {
        digits = "0" + digits;
    }
    return "R" + digits;
}

// 显示主菜单，完整列出系统功能
void showMenu()
{
    cout << endl;
    cout << "================ 图书借阅信息管理系统 ================" << endl;
    cout << "  [文件管理]" << endl;
    cout << "   1. 从文件加载数据" << endl;
    cout << "   2. 保存数据到文件" << endl;
    cout << "  [查询检索]" << endl;
    cout << "   3. 按书号精确查询" << endl;
    cout << "   4. 按书名/作者关键字查询" << endl;
    cout << "   5. 按分类浏览图书" << endl;
    cout << "  [图书维护]" << endl;
    cout << "   6. 显示全部图书" << endl;
    cout << "   7. 新书入库" << endl;
    cout << "   8. 修改图书信息" << endl;
    cout << "   9. 删除图书" << endl;
    cout << "  [借阅业务]" << endl;
    cout << "  10. 显示全部借阅记录" << endl;
    cout << "  11. 借书登记" << endl;
    cout << "  12. 还书登记" << endl;
    cout << "  [排序统计]" << endl;
    cout << "  13. 按书名升序输出" << endl;
    cout << "  14. 按借阅量降序输出" << endl;
    cout << "  15. 馆藏总量统计" << endl;
    cout << "  16. 各分类馆藏占比" << endl;
    cout << "  [特色功能]" << endl;
    cout << "  17. 逾期未还提醒" << endl;
    cout << "  18. 热门图书 TOP5" << endl;
    cout << "  19. 同类图书推荐" << endl;
    cout << "   0. 保存并退出" << endl;
    cout << "======================================================" << endl;
    cout << "请选择功能编号：";
}

// 打印一条图书的完整信息
void printBook(BookNode* p)
{
    cout << "书号：" << p->isbn << endl;
    cout << "书名：" << p->title << endl;
    cout << "作者：" << p->author << endl;
    cout << "出版社：" << p->press << endl;
    cout << "分类：" << p->category << endl;
    cout << "馆藏总数：" << p->total << "  在架数量：" << p->available
         << "  累计借阅：" << p->borrowCount << endl;
}

// 按书号精确查询
void queryBookByIsbn(BookNode* head)
{
    string isbn;
    cout << "请输入书号：";
    cin >> isbn;
    BookNode* p = findByIsbn(head, isbn);
    if (p == NULL)
    {
        cout << "未找到书号为 " << isbn << " 的图书。" << endl;
        return;
    }
    printBook(p);
}

// 显示全部借阅记录
void showBorrowRecords(BorrowNode* head)
{
    BorrowNode* p = head;
    int count = 0;
    cout << "记录号\t书号\t借书人\t借出日期\t应还日期\t是否归还" << endl;
    cout << "--------------------------------------------------------" << endl;
    while (p != NULL)
    {
        cout << p->id << '\t' << p->isbn << '\t' << p->borrower << '\t'
             << p->borrowDate << '\t' << p->dueDate << '\t'
             << (p->returned ? "已还" : "未还") << endl;
        count++;
        p = p->next;
    }
    if (count == 0)
    {
        cout << "暂无借阅记录。" << endl;
    }
}

// 新书入库
void addNewBook(BookNode*& head)
{
    BookNode book{};
    cout << "请输入书号："; cin >> book.isbn;
    cout << "请输入书名："; cin >> book.title;
    cout << "请输入作者："; cin >> book.author;
    cout << "请输入出版社："; cin >> book.press;
    cout << "请输入分类："; cin >> book.category;
    int total = readInt("请输入馆藏总数：");
    int available = readInt("请输入在架数量：");
    if (total < 0 || available < 0)
    {
        cout << "输入失败，新书入库取消。" << endl;
        return;
    }
    book.total = total;
    book.available = available;
    book.borrowCount = 0;

    if (findBookByIsbn(head, book.isbn) != NULL)
    {
        cout << "书号 " << book.isbn << " 已存在，不能重复入库。" << endl;
        return;
    }
    if (book.available > book.total)
    {
        cout << "在架数量不能大于馆藏总数，新书入库失败。" << endl;
        return;
    }
    addBook(head, book);
    cout << "新书入库成功。" << endl;
}

// 修改图书信息
void modifyBook(BookNode* head)
{
    string isbn;
    cout << "请输入要修改的书号：";
    cin >> isbn;
    BookNode* old = findBookByIsbn(head, isbn);
    if (old == NULL)
    {
        cout << "未找到书号为 " << isbn << " 的图书，修改失败。" << endl;
        return;
    }
    printBook(old);
    BookNode info{};
    info.isbn = isbn;
    cout << "请输入新书名："; cin >> info.title;
    cout << "请输入新作者："; cin >> info.author;
    cout << "请输入新出版社："; cin >> info.press;
    cout << "请输入新分类："; cin >> info.category;
    int total = readInt("请输入新馆藏总数：");
    int available = readInt("请输入新在架数量：");
    if (total < 0 || available < 0)
    {
        cout << "输入失败，修改取消。" << endl;
        return;
    }
    if (available > total)
    {
        cout << "在架数量不能大于馆藏总数，修改失败。" << endl;
        return;
    }
    info.total = total;
    info.available = available;
    info.borrowCount = old->borrowCount;   // 累计借阅次数不手工改动
    if (updateBook(head, isbn, info))
    {
        cout << "图书信息修改成功。" << endl;
    }
    else
    {
        cout << "图书信息修改失败。" << endl;
    }
}

// 删除图书（存在未还记录时不允许删除）
void removeBook(BookNode*& bookHead, BorrowNode* borrowHead)
{
    string isbn;
    cout << "请输入要删除的书号：";
    cin >> isbn;
    if (findBookByIsbn(bookHead, isbn) == NULL)
    {
        cout << "未找到书号为 " << isbn << " 的图书，删除失败。" << endl;
        return;
    }
    BorrowNode* r = borrowHead;
    while (r != NULL)
    {
        if (r->isbn == isbn && !r->returned)
        {
            cout << "该书还有未归还的借阅记录（" << r->id << "），不能删除。" << endl;
            return;
        }
        r = r->next;
    }
    if (deleteBook(bookHead, isbn))
    {
        cout << "图书删除成功。" << endl;
    }
    else
    {
        cout << "图书删除失败。" << endl;
    }
}

// 借书登记：图书在架数减一、借阅次数加一，并新增一条借阅记录
void borrowBook(BookNode*& bookHead, BorrowNode*& borrowHead)
{
    string isbn, borrower, borrowDate, dueDate;
    cout << "请输入书号："; cin >> isbn;
    BookNode* book = findBookByIsbn(bookHead, isbn);
    if (book == NULL)
    {
        cout << "未找到该书，借书失败。" << endl;
        return;
    }
    if (book->available <= 0)
    {
        cout << "该书已无在架复本，借书失败。" << endl;
        return;
    }
    cout << "请输入借书人："; cin >> borrower;
    cout << "请输入借出日期(YYYY-MM-DD)："; cin >> borrowDate;
    cout << "请输入应还日期(YYYY-MM-DD)："; cin >> dueDate;
    if (dueDate < borrowDate)
    {
        cout << "应还日期早于借出日期，借书失败。" << endl;
        return;
    }

    BorrowNode record{};
    record.id = makeRecordId(borrowHead);
    record.isbn = isbn;
    record.borrower = borrower;
    record.borrowDate = borrowDate;
    record.dueDate = dueDate;
    record.returned = false;
    record.next = NULL;

    addRecord(borrowHead, record);
    book->available--;
    book->borrowCount++;
    cout << "借书成功！记录号：" << record.id << "，书名：《" << book->title << "》" << endl;
}

// 还书登记：借阅记录置为已还，并在架数加一
void returnBook(BookNode*& bookHead, BorrowNode*& borrowHead)
{
    string id;
    cout << "请输入借阅记录号：";
    cin >> id;
    BorrowNode* record = findRecord(borrowHead, id);
    if (record == NULL)
    {
        cout << "未找到该借阅记录，还书失败。" << endl;
        return;
    }
    if (record->returned)
    {
        cout << "该记录已归还，无需重复还书。" << endl;
        return;
    }
    BookNode* book = findBookByIsbn(bookHead, record->isbn);
    if (book == NULL)
    {
        cout << "未找到记录对应的图书，还书失败。" << endl;
        return;
    }
    record->returned = true;
    book->available++;
    if (book->available > book->total)
    {
        book->available = book->total;
    }
    cout << "还书成功！《" << book->title << "》已归还，当前在架 "
         << book->available << " 册。" << endl;
}

// 逾期提醒：由用户输入今天的日期
void showOverdue(BorrowNode* head)
{
    string today;
    cout << "请输入今天日期(YYYY-MM-DD)：";
    cin >> today;
    overdueReminder(head, today);
}

// 按关键字查询
void searchKeyword(BookNode* head)
{
    string keyword;
    cout << "请输入书名或作者关键字：";
    cin >> keyword;
    searchByKeyword(head, keyword);
}

// 按分类浏览
void browseCategory(BookNode* head)
{
    string category;
    cout << "请输入分类名称：";
    cin >> category;
    browseByCategory(head, category);
}

// 同类图书推荐
void recommendSameCategory(BookNode* head)
{
    string isbn;
    cout << "请输入作为参考的书号：";
    cin >> isbn;
    recommendByCategory(head, isbn);
}

int main()
{
    BookNode* books = NULL;
    BorrowNode* borrows = NULL;

    // 启动时自动加载样例数据
    bool booksLoaded = loadBooks(books, BOOK_FILE);
    bool borrowsLoaded = loadBorrowRecords(borrows, BORROW_FILE);
    if (booksLoaded && borrowsLoaded)
    {
        cout << "初始数据加载成功。" << endl;
    }
    else
    {
        cout << "初始数据加载不完整，可通过菜单 1 重新加载。" << endl;
    }

    while (true)
    {
        showMenu();
        int choice = readInt("");
        if (choice < 0)
        {
            break;
        }
        if (choice == 0)
        {
            cout << "感谢使用，正在保存数据并退出..." << endl;
            break;
        }

        switch (choice)
        {
        case 1:
            if (loadBooks(books, BOOK_FILE) && loadBorrowRecords(borrows, BORROW_FILE))
                cout << "数据加载成功。" << endl;
            else
                cout << "数据加载失败，请检查 data 目录下的文件。" << endl;
            break;
        case 2:
            if (saveBooks(books, BOOK_FILE) && saveBorrowRecords(borrows, BORROW_FILE))
                cout << "数据保存成功。" << endl;
            else
                cout << "数据保存失败。" << endl;
            break;
        case 3:
            queryBookByIsbn(books);
            break;
        case 4:
            searchKeyword(books);
            break;
        case 5:
            browseCategory(books);
            break;
        case 6:
            displayAllBooks(books);
            break;
        case 7:
            addNewBook(books);
            break;
        case 8:
            modifyBook(books);
            break;
        case 9:
            removeBook(books, borrows);
            break;
        case 10:
            showBorrowRecords(borrows);
            break;
        case 11:
            borrowBook(books, borrows);
            break;
        case 12:
            returnBook(books, borrows);
            break;
        case 13:
            sortByTitle(books);
            break;
        case 14:
            sortByBorrow(books);
            break;
        case 15:
            bookStatistics(books);
            break;
        case 16:
            categoryStatistics(books);
            break;
        case 17:
            showOverdue(borrows);
            break;
        case 18:
            top5Books(books);
            break;
        case 19:
            recommendSameCategory(books);
            break;
        default:
            cout << "无效的功能编号，请重新选择。" << endl;
            break;
        }
    }

    saveBooks(books, BOOK_FILE);
    saveBorrowRecords(borrows, BORROW_FILE);
    clearBookList(books);
    clearList(borrows);
    return 0;
}
