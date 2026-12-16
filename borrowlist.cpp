#include "borrowlist.h"
#include <iostream>
using namespace std;

void addRecord(BorrowNode*& head, BorrowNode record)
{
    BorrowNode* p = new BorrowNode{};

    *p = record;
    p->next = nullptr;

    if (head == nullptr)
    {
        head = p;
    }
    else
    {
        BorrowNode* q = head;
        while(q->next != nullptr){
            q = q->next;
        }
        q->next = p;
    }
}

void displayAll(BorrowNode* head)
{
    BorrowNode* q = head;
    while(q != nullptr)
    {
        cout << q->id << ' ' << q->borrower << endl;
        q = q->next;
    }
}

BorrowNode* findRecord( BorrowNode* head, string id)
{
    BorrowNode* q = head;
    while(q != nullptr)
    {
        if(q->id == id)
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