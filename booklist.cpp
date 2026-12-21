#include "booklist.h"
#include <iostream>
using namespace std;


void addBook(BookNode*& head, BookNode book)
{
    BookNode* p = new BookNode{};   // 申请一个新结点

    *p = book;                      // 把传进来的图书数据拷进去
    p->next = nullptr;              // 新结点暂时没有下一个

    if (head == nullptr)            // 链表为空：新结点就是头结点
    {
        head = p;
    }
    else                            // 链表非空：走到最后一个结点，接上去
    {
        BookNode* q = head;
        while (q->next != nullptr)
        {
            q = q->next;
        }
        q->next = p;
    }
}

// 遍历输出全部图书
void displayAllBooks(BookNode* head)
{
    BookNode* q = head;
    while (q != nullptr)
    {
        cout << q->isbn << ' ' << q->title << ' ' << q->author
             << ' ' << q->press << ' ' << q->category
             << ' ' << q->total << ' ' << q->available
             << ' ' << q->borrowCount << endl;
        q = q->next;
    }
}

// 按书号查找，找到返回结点指针，未找到返回 NULL
BookNode* findBookByIsbn(BookNode* head, string isbn)
{
    BookNode* q = head;
    while (q != nullptr)
    {
        if (q->isbn == isbn)
        {
            return q;
        }
        else
        {
            q = q->next;
        }
    }
    return nullptr;
}

// 按书号修改图书信息，成功返回 true，未找到返回 false
bool updateBook(BookNode* head, string isbn, BookNode newInfo)
{
    BookNode* q = findBookByIsbn(head, isbn);   // 先找到要改的结点
    if (q == nullptr)
    {
        return false;                           // 没找到，修改失败
    }
    q->title = newInfo.title;                   // 逐个字段更新
    q->author = newInfo.author;
    q->press = newInfo.press;
    q->category = newInfo.category;
    q->total = newInfo.total;
    q->available = newInfo.available;
    q->borrowCount = newInfo.borrowCount;
    return true;
}

// 按书号删除图书，成功返回 true，未找到返回 false
bool deleteBook(BookNode*& head, string isbn)
{
    BookNode* prev = nullptr;   // 记录前一个结点
    BookNode* curr = head;      // 当前检查的结点
    while (curr != nullptr)
    {
        if (curr->isbn == isbn)
        {
            if (curr == head)   // 要删的是头结点
            {
                head = curr->next;
                delete curr;
                return true;
            }
            prev->next = curr->next;   // 要删的是中间或尾结点，让前结点跳过它
            delete curr;
            return true;
        }
        prev = curr;
        curr = curr->next;
    }
    return false;
}

// 清空整条链表，释放全部结点内存
void clearBookList(BookNode*& head)
{
    while (head != nullptr)
    {
        BookNode* p = head;
        head = head->next;
        delete p;
    }
}
