#ifndef BORROWLIST_H
#define BORROWLIST_H

#include <string>

struct BorrowNode
{
    std::string id;
    std::string isbn;
    std::string borrower;
    std::string borrowDate;
    std::string dueDate;
    bool returned;

    BorrowNode* next;
};

class BorrowList
{
private:
    BorrowNode* head;

public:
    BorrowList();

    bool addRecord(const BorrowNode& record);

    void displayAll() const;
};

#endif