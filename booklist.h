#ifndef BOOKLIST_H
#define BOOKLIST_H

#include <string>

struct BookNode
{
    std::string isbn;        // 书号，唯一标识
    std::string title;       // 书名
    std::string author;      // 作者
    std::string press;       // 出版社
    std::string category;    // 分类
    int total;               // 馆藏总数
    int available;           // 在架数量
    int borrowCount;         // 累计借阅次数
    BookNode* next;          // 指向下一个结点
};

// ---------- 图书链表基本操作（写法仿照 borrowlist.h） ----------

// 尾插一本新书
void addBook(BookNode*& head, BookNode book);

// 遍历输出全部图书
void displayAllBooks(BookNode* head);

// 按书号查找，找到返回结点指针，未找到返回 NULL
BookNode* findBookByIsbn(BookNode* head, std::string isbn);

// 按书号修改图书信息，成功返回 true，未找到返回 false
bool updateBook(BookNode* head, std::string isbn, BookNode newInfo);

// 按书号删除图书，成功返回 true，未找到返回 false
bool deleteBook(BookNode*& head, std::string isbn);

// 清空整条链表，释放全部结点内存
void clearBookList(BookNode*& head);

#endif
