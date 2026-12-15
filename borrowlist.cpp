#include "borrowlist.h"
#include <iostream>

BorrowList::BorrowList()
{
    head = nullptr;
}

bool BorrowList::addRecord(const BorrowNode& record)
{
    BorrowNode* p = new BorrowNode{};
    *p = record;
    p->next = nullptr;
    if (head == nullptr){
        head = p;
    }
}