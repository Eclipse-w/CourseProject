#ifndef COMMON_H
#define COMMON_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ID_LEN 12
#define MAX_NAME_LEN 20
#define MAX_COLLEGE_LEN 30
#define MAX_COURSE_ID_LEN 8
#define MAX_COURSE_NAME_LEN 30
#define MAX_SEMESTER_LEN 7
#define MAX_DATE_LEN 11

// 选课记录结构体（任务书规范，9字段）
typedef struct {
    char id[MAX_ID_LEN + 1];
    char name[MAX_NAME_LEN + 1];
    char college[MAX_COLLEGE_LEN + 1];
    char course_id[MAX_COURSE_ID_LEN + 1];
    char course_name[MAX_COURSE_NAME_LEN + 1];
    float credit;
    char semester[MAX_SEMESTER_LEN + 1];
    char date[MAX_DATE_LEN + 1];
    int score;
} StudentRecord;

// 工具函数：生成主键（学号#课程编号）
static inline void make_key(const StudentRecord *r, char *key) {
    sprintf(key, "%s#%s", r->id, r->course_id);
}

// 工具函数：比较两条记录是否主键相同
static inline int record_equal(const StudentRecord *a, const StudentRecord *b) {
    return strcmp(a->id, b->id) == 0 && strcmp(a->course_id, b->course_id) == 0;
}

// 工具函数：打印单条记录
static inline void print_record(const StudentRecord *r) {
    printf("%-12s | %-8s | %-12s | %-8s | %-16s | %4.1f | %-7s | %-10s | %3d\n",
           r->id, r->name, r->college, r->course_id, r->course_name,
           r->credit, r->semester, r->date, r->score);
}

#endif