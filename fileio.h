#ifndef FILEIO_H
#define FILEIO_H

#include<string>
#include "borrowlist.h"
#include "booklist.h"

void readFile(std::string filename);

bool loadBorrowRecords(BorrowNode*& head, std::string filename);

bool saveBorrowRecords(BorrowNode* head, std::string filename);

bool loadBooks(BookNode*& head, std::string filename);

bool saveBooks(BookNode* head, std::string filename);

#endif