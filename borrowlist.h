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

void addRecord(BorrowNode*& head, BorrowNode record);

void displayAll(BorrowNode* head);

BorrowNode* findRecord(BorrowNode* head, std::string id);

bool updateRecord(BorrowNode* head, std::string id, std::string newBorrower);

bool deleteRecord(BorrowNode*& head, std::string id);

void clearList(BorrowNode*& head);

#endif