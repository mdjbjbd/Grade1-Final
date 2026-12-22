#ifndef FILEIO_H
#define FILEIO_H

#include<string>
#include "borrowlist.h"

void readFile(std::string filename);

bool loadBorrowRecords(BorrowNode*& head, std::string filename);

bool saveBorrowRecords(BorrowNode* head, std::string filename);

#endif