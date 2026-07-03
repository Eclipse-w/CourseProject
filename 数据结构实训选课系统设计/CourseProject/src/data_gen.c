#include "data_gen.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

static void random_str(char *s, int len) {
    const char charset[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";
    for (int i = 0; i < len - 1; i++) s[i] = charset[rand() % (sizeof(charset) - 1)];
    s[len - 1] = '\0';
}

void generate_mock_data(const char *filename, int count) {
    FILE *fp = fopen(filename, "w");
    if (!fp) { perror("fopen"); return; }
    fprintf(fp, "id,name,college,course_id,course_name,credit,semester,date,score\n");
    srand((unsigned)time(NULL));
    const char *colleges[] = {"计算机学院", "软件学院", "人工智能学院", "数学学院", "物理学院"};
    const char *courses[] = {"数据结构", "操作系统", "计算机网络", "数据库原理", "算法设计"};
    const char *course_ids[] = {"CS101", "CS102", "CS103", "CS104", "CS105"};
    for (int i = 0; i < count; i++) {
        StudentRecord r;
        sprintf(r.id, "%012d", 2024000000 + i);
        char name[20];
        random_str(name, 6 + rand() % 5);
        strcpy(r.name, name);
        strcpy(r.college, colleges[rand() % 5]);
        strcpy(r.course_id, course_ids[rand() % 5]);
        strcpy(r.course_name, courses[rand() % 5]);
        r.credit = 2.0 + (rand() % 5) * 0.5;
        int year = 2020 + rand() % 7;
        int sem = rand() % 2 + 1;
        sprintf(r.semester, "%d-%02d", year, sem);
        sprintf(r.date, "%d-%02d-%02d", year, 1 + rand() % 12, 1 + rand() % 28);
        r.score = 60 + rand() % 41;
        fprintf(fp, "%s,%s,%s,%s,%s,%.1f,%s,%s,%d\n",
                r.id, r.name, r.college, r.course_id, r.course_name,
                r.credit, r.semester, r.date, r.score);
    }
    fclose(fp);
    printf("? 生成 %d 条记录到 %s\n", count, filename);
}

int load_data_from_csv(const char *filename, List *list, AVLNode **avl_root, HashTable *hash_table) {
    FILE *fp = fopen(filename, "r");
    if (!fp) { perror("fopen"); return -1; }

    char line[1024];
    fgets(line, sizeof(line), fp); // 跳过表头

    int count = 0;
    int line_num = 1;
    while (fgets(line, sizeof(line), fp)) {
        line_num++;
        // 去除行尾换行符
        line[strcspn(line, "\r\n")] = 0;
        if (strlen(line) == 0) continue;

        // 使用 strtok 分割（会破坏原字符串，但我们用的是副本 line）
        char *token;
        int field = 0;
        StudentRecord *r = (StudentRecord*)malloc(sizeof(StudentRecord));
        // 清空结构体（防止残留）
        memset(r, 0, sizeof(StudentRecord));

        // 开始分割（注意：strtok 在 MinGW 下可用）
        token = strtok(line, ",");
        while (token != NULL && field < 9) {
            // 去除前导和尾随空格
            while (*token == ' ') token++;
            char *end = token + strlen(token) - 1;
            while (end > token && *end == ' ') { *end = '\0'; end--; }

            switch (field) {
                case 0: strcpy(r->id, token); break;
                case 1: strcpy(r->name, token); break;
                case 2: strcpy(r->college, token); break;
                case 3: strcpy(r->course_id, token); break;
                case 4: strcpy(r->course_name, token); break;
                case 5: r->credit = atof(token); break;
                case 6: strcpy(r->semester, token); break;
                case 7: strcpy(r->date, token); break;
                case 8: r->score = atoi(token); break;
            }
            field++;
            token = strtok(NULL, ",");
        }

        if (field != 9) {
            printf("?? 第 %d 行解析失败（只有 %d 个字段），跳过: %s\n", line_num, field, line);
            free(r);
            continue;
        }

        // 插入三种结构
        list_insert(list, r);
        *avl_root = avl_insert(*avl_root, r);
        hash_insert(hash_table, r);
        count++;
    }

    fclose(fp);
    printf("? 成功加载 %d 条记录（共解析 %d 行）\n", count, line_num - 1);
    return count;
}

// 保存链表数据到CSV文件
void save_to_csv(const char *filename, List *list) {
    FILE *fp = fopen(filename, "w");
    if (!fp) {
        printf("? 错误：无法打开文件 %s 进行保存！\n", filename);
        return;
    }

    // 写入表头（必须和加载时的格式完全一致）
    fprintf(fp, "id,name,college,course_id,course_name,credit,semester,date,score\n");

    ListNode *cur = list->head;
    int count = 0;
    while (cur) {
        StudentRecord *r = cur->record;
        // 注意：格式要和 generate_mock_data / load 中的格式严格匹配
        fprintf(fp, "%s,%s,%s,%s,%s,%.1f,%s,%s,%d\n",
                r->id, r->name, r->college, r->course_id, r->course_name,
                r->credit, r->semester, r->date, r->score);
        cur = cur->next;
        count++;
    }

    fclose(fp);
    printf("? 数据持久化成功：已将 %d 条记录保存到 %s\n", count, filename);
}

// ============ 长沙学院真实数据集生成（用于附加任务） ============

// 16个学院（真实）
static const char *colleges[] = {
    "土木工程学院", "机电工程学院", "计算机科学与工程学院",
    "数学学院", "电子信息与电气工程学院", "生物与化学工程学院",
    "材料与环境工程学院", "体育学院", "法学院",
    "马栏山新媒体学院", "外国语学院", "经济与管理学院",
    "艺术设计学院", "音乐学院", "马克思主义学院", "继续教育学院"
};
static const int COLLEGE_COUNT = 16;

// 20门课程
typedef struct {
    char id[8];
    char name[30];
    float credit;
    char college[30];
} Course;

static Course courses[] = {
    {"CS101", "数据结构与算法", 3.5, "计算机科学与工程学院"},
    {"CS102", "操作系统原理", 3.0, "计算机科学与工程学院"},
    {"CS103", "计算机网络", 3.0, "计算机科学与工程学院"},
    {"CS104", "数据库系统原理", 3.5, "计算机科学与工程学院"},
    {"CS105", "软件工程", 3.0, "计算机科学与工程学院"},
    {"CS106", "人工智能导论", 2.5, "计算机科学与工程学院"},
    {"CS107", "网络空间安全", 3.0, "计算机科学与工程学院"},
    {"ME101", "机械设计基础", 3.0, "机电工程学院"},
    {"ME102", "智能制造工程", 3.0, "机电工程学院"},
    {"EE101", "电路原理", 3.0, "电子信息与电气工程学院"},
    {"EE102", "通信原理", 3.0, "电子信息与电气工程学院"},
    {"BC101", "生物化学", 3.0, "生物与化学工程学院"},
    {"BC102", "生物工程导论", 2.5, "生物与化学工程学院"},
    {"MA101", "数学分析", 4.0, "数学学院"},
    {"MA102", "数据科学导论", 3.0, "数学学院"},
    {"CE101", "土木工程材料", 3.0, "土木工程学院"},
    {"CE102", "工程力学", 3.5, "土木工程学院"},
    {"LA101", "法理学", 3.0, "法学院"},
    {"MD101", "数字媒体技术", 3.0, "艺术设计学院"},
    {"MD102", "虚拟现实技术", 3.0, "艺术设计学院"}
};
static const int COURSE_COUNT = 20;

// 辅助：生成随机姓名
static void random_name(char *name) {
    const char *surnames[] = {"张","王","李","刘","陈","杨","黄","赵","周","吴",
                              "徐","孙","马","朱","胡","林","郭","何","高","罗",
                              "郑","梁","谢","宋","唐","许","韩","冯","邓","曹",
                              "彭","曾","萧","田","董","潘","袁","蔡","蒋","余",
                              "于","叶","杜","苏","魏","吕","丁","任","姚","沈"};
    const char *given_names[] = {"伟","芳","娜","秀英","敏","静","丽","强","磊","洋",
                                 "勇","艳","杰","倩","涛","明","超","秀兰","霞","平",
                                 "刚","桂英","涛","慧","建","文","华","飞","玉兰","斌",
                                 "宇","鑫","浩","然","博","文","轩","宇","辰","怡",
                                 "彤","萱","妍","琦","珂","玥","瑶","瑾","瑜","琪"};
    int surname_idx = rand() % 50;
    int given_len = (rand() % 2) + 1;
    char given[10] = "";
    for (int i = 0; i < given_len; i++) {
        strcat(given, given_names[rand() % 50]);
    }
    sprintf(name, "%s%s", surnames[surname_idx], given);
}

// 生成12位学号
static void generate_id(char *id, int year, int college_code, int seq) {
    sprintf(id, "%04d%02d%06d", year, college_code, seq);
}

// 生成一个数据集（供菜单调用）
void generate_dataset(const char *filename, int count) {
    FILE *fp = fopen(filename, "w");
    if (!fp) {
        printf("? 无法创建文件: %s\n", filename);
        return;
    }
    fprintf(fp, "id,name,college,course_id,course_name,credit,semester,date,score\n");
    srand((unsigned)time(NULL));
    int years[] = {2020, 2021, 2022, 2023, 2024, 2025, 2026};
    int year_count = 7;

    for (int i = 0; i < count; i++) {
        StudentRecord r;
        int year = years[rand() % year_count];
        int college_code = 1 + (rand() % 16);
        int seq = 1 + (rand() % 999999);
        generate_id(r.id, year, college_code, seq);
        random_name(r.name);
        strcpy(r.college, colleges[rand() % COLLEGE_COUNT]);
        int course_idx = rand() % COURSE_COUNT;
        strcpy(r.course_id, courses[course_idx].id);
        strcpy(r.course_name, courses[course_idx].name);
        r.credit = courses[course_idx].credit;
        int semester_year = year + (rand() % 4);
        if (semester_year > 2026) semester_year = 2026;
        int sem = (rand() % 2) + 1;
        sprintf(r.semester, "%d-%02d", semester_year, sem);
        int month = 1 + (rand() % 12);
        int day = 1 + (rand() % 28);
        sprintf(r.date, "%d-%02d-%02d", semester_year, month, day);
        int score;
        do {
            score = (int)(75 + (rand() % 100 - 50) * 0.24);
        } while (score < 50 || score > 100);
        r.score = score;
        fprintf(fp, "%s,%s,%s,%s,%s,%.1f,%s,%s,%d\n",
                r.id, r.name, r.college, r.course_id, r.course_name,
                r.credit, r.semester, r.date, r.score);
    }
    fclose(fp);
    printf("? 成功生成 %d 条记录到 %s\n", count, filename);
}