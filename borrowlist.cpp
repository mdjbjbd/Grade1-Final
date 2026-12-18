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

bool updateRecord(BorrowNode* head, string id, string newBorrower)
{
    BorrowNode* q = findRecord(head, id);
    if(q == nullptr)
    {
        return false;
    }
    q->borrower = newBorrower;
    return true;
}

bool deleteRecord(BorrowNode*& head, string id)
{
    BorrowNode* prev = nullptr;
    BorrowNode* curr = head;
    while(curr != nullptr)
    {
        if(curr->id == id)
        {
            if(curr == head)
            {
                head = curr->next;
                delete curr;
                return true;
            }
            prev->next = curr->next;
            delete curr;
            return true;
        }
        prev = curr;
        curr = curr->next;
    }
    return false;
}

void clearList(BorrowNode*& head)
{
    while(head != nullptr)
    {
        BorrowNode* p = head;
        head = head->next;
        delete p;
    }
}