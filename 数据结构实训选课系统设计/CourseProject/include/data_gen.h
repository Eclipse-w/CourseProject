#ifndef DATA_GEN_H
#define DATA_GEN_H

#include "common.h"
#include "list.h"
#include "avl.h"
#include "hash.h"

void generate_mock_data(const char *filename, int count);
int load_data_from_csv(const char *filename, List *list, AVLNode **avl_root, HashTable *hash_table);

// 保存链表数据到CSV文件
void save_to_csv(const char *filename, List *list);

void generate_dataset(const char *filename, int count);

#endif