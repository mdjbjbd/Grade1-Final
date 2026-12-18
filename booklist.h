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

#endif
