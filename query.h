#ifndef QUERY_H
#define QUERY_H

#include <string>
#include "booklist.h"
#include "borrowlist.h"

// ---------- F2 查询检索 ----------

// 按书号精确查询，找到返回结点指针，未找到返回 NULL
BookNode* findByIsbn(BookNode* head, const std::string& isbn);

// 按书名/作者关键字模糊查询并输出（手写子串查找）
void searchByKeyword(BookNode* head, const std::string& keyword);

// 按分类浏览并输出
void browseByCategory(BookNode* head, const std::string& category);

// ---------- F5 排序统计 ----------

// 按书名升序输出（用指针数组排序，不改动原链表）
void sortByTitle(BookNode* head);

// 按借阅量降序输出（用指针数组排序，不改动原链表）
void sortByBorrow(BookNode* head);

// 馆藏统计：馆藏总数、在架总数、累计借阅次数
void bookStatistics(BookNode* head);

// 各分类馆藏占比（平行数组计数）
void categoryStatistics(BookNode* head);

// ---------- F6 特色功能 ----------

// 逾期未还提醒：today 为 YYYY-MM-DD，按字典序比较日期
void overdueReminder(BorrowNode* head, const std::string& today);

// 热门图书 TOP5：按 borrowCount 降序
void top5Books(BookNode* head);

// 同类图书推荐：按给定书号找到该书分类，输出同分类其他图书
void recommendByCategory(BookNode* head, const std::string& isbn);

#endif
