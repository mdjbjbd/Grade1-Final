// 查询检索(F2) + 排序统计(F5) + 特色功能(F6)
#include "query.h"
#include <iostream>
using namespace std;

const int MAX_BOOKS = 1000;   // 指针数组容量，取足够大的常量

// 手写子串查找：逐个字符比较
static bool contains(const string& text, const string& key)
{
    if (key.length() == 0) return true;
    for (int i = 0; i <= (int)text.length() - (int)key.length(); i++)
    {
        bool same = true;
        for (int j = 0; j < (int)key.length(); j++)
        {
            if (text[i + j] != key[j]) { same = false; break; }
        }
        if (same) return true;
    }
    return false;
}

// 把链表里的结点指针收集到指针数组
static int collectBooks(BookNode* head, BookNode* arr[])
{
    int n = 0;
    BookNode* p = head;
    while (p != NULL && n < MAX_BOOKS)
    {
        arr[n++] = p;
        p = p->next;
    }
    return n;
}

// ---------- F2 查询检索 ----------

BookNode* findByIsbn(BookNode* head, const string& isbn)
{
    BookNode* p = head;
    while (p != NULL)
    {
        if (p->isbn == isbn) return p;
        p = p->next;
    }
    return NULL;
}

void searchByKeyword(BookNode* head, const string& keyword)
{
    BookNode* p = head;
    int found = 0;
    cout << "书号\t书名\t作者\t分类\t在架" << endl;
    cout << "--------------------------------" << endl;
    while (p != NULL)
    {
        if (contains(p->title, keyword) || contains(p->author, keyword))
        {
            cout << p->isbn << '\t' << p->title << '\t' << p->author << '\t'
                 << p->category << '\t' << p->available << endl;
            found++;
        }
        p = p->next;
    }
    if (found == 0) cout << "未找到相关图书。" << endl;
}

void browseByCategory(BookNode* head, const string& category)
{
    BookNode* p = head;
    int found = 0;
    cout << "书号\t书名\t作者\t在架" << endl;
    cout << "--------------------------------" << endl;
    while (p != NULL)
    {
        if (p->category == category)
        {
            cout << p->isbn << '\t' << p->title << '\t' << p->author << '\t'
                 << p->available << endl;
            found++;
        }
        p = p->next;
    }
    if (found == 0) cout << "该分类下暂无图书。" << endl;
}

// ---------- F5 排序统计 ----------

// 对指针数组做选择排序（第4讲数组排序思想），比较书名，升序
static void selectSortByTitle(BookNode* arr[], int n)
{
    for (int i = 0; i < n - 1; i++)
    {
        int min = i;
        for (int j = i + 1; j < n; j++)
        {
            if (arr[j]->title < arr[min]->title) min = j;
        }
        if (min != i)
        {
            BookNode* t = arr[i];
            arr[i] = arr[min];
            arr[min] = t;
        }
    }
}

// 对指针数组做选择排序，比较借阅次数，降序
static void selectSortByBorrow(BookNode* arr[], int n)
{
    for (int i = 0; i < n - 1; i++)
    {
        int max = i;
        for (int j = i + 1; j < n; j++)
        {
            if (arr[j]->borrowCount > arr[max]->borrowCount) max = j;
        }
        if (max != i)
        {
            BookNode* t = arr[i];
            arr[i] = arr[max];
            arr[max] = t;
        }
    }
}

static void printBooks(BookNode* arr[], int n)
{
    cout << "书号\t书名\t作者\t分类\t在架\t借阅次数" << endl;
    cout << "----------------------------------------" << endl;
    for (int i = 0; i < n; i++)
    {
        BookNode* p = arr[i];
        cout << p->isbn << '\t' << p->title << '\t' << p->author << '\t'
             << p->category << '\t' << p->available << '\t' << p->borrowCount << endl;
    }
}

void sortByTitle(BookNode* head)
{
    BookNode* arr[MAX_BOOKS];
    int n = collectBooks(head, arr);
    selectSortByTitle(arr, n);
    cout << "按书名升序：" << endl;
    printBooks(arr, n);
}

void sortByBorrow(BookNode* head)
{
    BookNode* arr[MAX_BOOKS];
    int n = collectBooks(head, arr);
    selectSortByBorrow(arr, n);
    cout << "按借阅量降序：" << endl;
    printBooks(arr, n);
}

void bookStatistics(BookNode* head)
{
    int total = 0, available = 0, borrowed = 0;
    BookNode* p = head;
    while (p != NULL)
    {
        total += p->total;
        available += p->available;
        borrowed += p->borrowCount;
        p = p->next;
    }
    cout << "馆藏总数：" << total << " 册" << endl;
    cout << "在架总数：" << available << " 册" << endl;
    cout << "累计借阅次数：" << borrowed << " 次" << endl;
}

void categoryStatistics(BookNode* head)
{
    // 两个平行数组：分类名 + 该分类馆藏量
    string cats[50];
    int counts[50];
    int n = 0;

    BookNode* p = head;
    while (p != NULL)
    {
        int k = -1;
        for (int i = 0; i < n; i++)
        {
            if (cats[i] == p->category) { k = i; break; }
        }
        if (k == -1)
        {
            cats[n] = p->category;
            counts[n] = p->total;
            n++;
        }
        else
        {
            counts[k] += p->total;
        }
        p = p->next;
    }

    int total = 0;
    for (int i = 0; i < n; i++) total += counts[i];

    cout << "分类\t馆藏\t占比" << endl;
    cout << "----------------------" << endl;
    for (int i = 0; i < n; i++)
    {
        double rate = total == 0 ? 0 : (double)counts[i] * 100 / total;
        cout << cats[i] << '\t' << counts[i] << '\t' << rate << '%' << endl;
    }
}

// ---------- F6 特色功能 ----------

void overdueReminder(BorrowNode* head, const string& today)
{
    BorrowNode* p = head;
    int n = 0;
    cout << "记录号\t书号\t借书人\t应还日期" << endl;
    cout << "------------------------------------" << endl;
    while (p != NULL)
    {
        if (!p->returned && p->dueDate < today)
        {
            cout << p->id << '\t' << p->isbn << '\t' << p->borrower
                 << '\t' << p->dueDate << endl;
            n++;
        }
        p = p->next;
    }
    if (n == 0) cout << "暂无逾期未还记录。" << endl;
}

void top5Books(BookNode* head)
{
    BookNode* arr[MAX_BOOKS];
    int n = collectBooks(head, arr);
    selectSortByBorrow(arr, n);
    cout << "热门图书 TOP5：" << endl;
    for (int i = 0; i < n && i < 5; i++)
    {
        cout << i + 1 << ". " << arr[i]->title
             << "（借阅 " << arr[i]->borrowCount << " 次）" << endl;
    }
}

void recommendByCategory(BookNode* head, const string& isbn)
{
    BookNode* book = findByIsbn(head, isbn);
    if (book == NULL)
    {
        cout << "未找到该书，无法推荐。" << endl;
        return;
    }
    cout << "与《" << book->title << "》同分类的图书：" << endl;
    browseByCategory(head, book->category);
}
