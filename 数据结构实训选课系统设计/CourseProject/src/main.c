#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "common.h"
#include "list.h"
#include "avl.h"
#include "hash.h"
#include "data_gen.h"

void performance_test(void);
// 外部函数声明（定义在 performance.c 中）
void run_performance_test(int n);

// 全局存储
List record_list;
AVLNode *avl_root = NULL;
HashTable *hash_table = NULL;

// 工具：打印记录（用于遍历）
void visit_print(StudentRecord *r) { print_record(r); }

// 1. 插入
void insert_record() {
    StudentRecord r;
    printf("学号(12位): "); scanf("%s", r.id);
    printf("姓名: "); scanf("%s", r.name);
    printf("学院: "); scanf("%s", r.college);
    printf("课程编号: "); scanf("%s", r.course_id);
    printf("课程名称: "); scanf("%s", r.course_name);
    printf("学分: "); scanf("%f", &r.credit);
    printf("学期(YYYY-MM): "); scanf("%s", r.semester);
    printf("日期(YYYY-MM-DD): "); scanf("%s", r.date);
    printf("成绩(0-100): "); scanf("%d", &r.score);

    StudentRecord *new_rec = (StudentRecord*)malloc(sizeof(StudentRecord));
    *new_rec = r;

    list_insert(&record_list, new_rec);
    avl_root = avl_insert(avl_root, new_rec);
    hash_insert(hash_table, new_rec);

    printf(" 当前链表大小: %d\n", record_list.size);
    printf(" 插入成功！当前链表共有 %d 条记录\n", record_list.size);
    save_to_csv("../data/records.csv", &record_list);
}

// 2. 删除
void delete_record() {
    char id[20], cid[20];
    printf("学号: "); scanf("%s", id);
    printf("课程编号: "); scanf("%s", cid);
    int found = 0;
    list_delete(&record_list, id, cid);
    avl_root = avl_delete(avl_root, id, cid, &found);
    hash_delete(hash_table, id, cid);
    if (found) printf("? 删除成功。\n");
    else printf(" 未找到该记录。\n");
    save_to_csv("../data/records.csv", &record_list);
}

// 3. 修改
void modify_record() {
    char id[20], cid[20];
    printf("学号: "); scanf("%s", id);
    printf("课程编号: "); scanf("%s", cid);
    StudentRecord *r = list_search(&record_list, id, cid);
    if (!r) { printf("? 未找到。\n"); return; }
    printf("当前成绩: %d\n", r->score);
    printf("新成绩: "); scanf("%d", &r->score);
    printf(" 修改成功。\n");
    save_to_csv("../data/records.csv", &record_list);
}

// 4. 查找
void search_record() {
    char id[20], cid[20];
    printf("学号: "); scanf("%s", id);
    printf("课程编号: "); scanf("%s", cid);
    StudentRecord *r = list_search(&record_list, id, cid);
    if (r) { printf("? 找到: "); print_record(r); }
    else printf(" 未找到。\n");
}

// 5. 显示所有
void show_all() {
    printf("\n=== 所有选课记录 (共 %d 条) ===\n", record_list.size);
    list_traverse(&record_list, visit_print);
}

// 6. 筛选与排序
// 用于 qsort 的比较函数
static int cmp_record(const void *a, const void *b) {
    StudentRecord *ra = *(StudentRecord**)a;
    StudentRecord *rb = *(StudentRecord**)b;
    if (ra->score != rb->score) return rb->score - ra->score;
    return strcmp(ra->id, rb->id);
}


// ==================== 多组合筛选（辅助定义） ====================

// 筛选条件类型
typedef enum {
    COND_NONE = 0,
    COND_COURSE_NAME,   // 课程名称（模糊）
    COND_SEMESTER,      // 学期（精确）
    COND_SCORE_RANGE,   // 成绩区间
    COND_COLLEGE        // 学院（精确）
} CondType;

// 单个筛选条件
typedef struct {
    CondType type;
    char str_val[MAX_COURSE_NAME_LEN + 1];  // 用于课程名、学期、学院
    int score_min;
    int score_max;
} FilterCond;

// 检查单条记录是否满足所有条件
static int record_matches(StudentRecord *r, FilterCond *conds, int cond_count) {
    for (int i = 0; i < cond_count; i++) {
        switch (conds[i].type) {
            case COND_COURSE_NAME:
                if (strstr(r->course_name, conds[i].str_val) == NULL)
                    return 0;
                break;
            case COND_SEMESTER:
                if (strcmp(r->semester, conds[i].str_val) != 0)
                    return 0;
                break;
            case COND_SCORE_RANGE:
                if (r->score < conds[i].score_min || r->score > conds[i].score_max)
                    return 0;
                break;
            case COND_COLLEGE:
                if (strcmp(r->college, conds[i].str_val) != 0)
                    return 0;
                break;
            default:
                break;
        }
    }
    return 1;
}

// 导出筛选结果到CSV
static void export_filter_result(StudentRecord **results, int count) {
    if (count == 0) {
        printf("无数据可导出。\n");
        return;
    }
    char filename[64];
    printf("请输入导出文件名（不含.csv，默认filter_result）: ");
    scanf("%s", filename);
    getchar();
    if (strlen(filename) == 0) {
        strcpy(filename, "filter_result");
    }
    char fullname[80];
    sprintf(fullname, "../data/%s.csv", filename);

    FILE *fp = fopen(fullname, "w");
    if (!fp) {
        printf("? 无法创建文件！\n");
        return;
    }
    fprintf(fp, "id,name,college,course_id,course_name,credit,semester,date,score\n");
    for (int i = 0; i < count; i++) {
        StudentRecord *r = results[i];
        fprintf(fp, "%s,%s,%s,%s,%s,%.1f,%s,%s,%d\n",
                r->id, r->name, r->college, r->course_id, r->course_name,
                r->credit, r->semester, r->date, r->score);
    }
    fclose(fp);
    printf("? 已导出 %d 条记录到 %s\n", count, fullname);
}

// 多条件筛选与排序
// 比较函数（用于筛选结果排序）
static int cmp_filter_result(const void *a, const void *b) {
    StudentRecord *ra = *(StudentRecord**)a;
    StudentRecord *rb = *(StudentRecord**)b;
    if (ra->score != rb->score) return rb->score - ra->score;
    return strcmp(ra->id, rb->id);
}

// 6. 多条件筛选与排序
void filter_and_sort() {
    if (record_list.size == 0) {
        printf("? 没有数据，请先加载或插入数据。\n");
        return;
    }

    FilterCond conds[20];
    int cond_count = 0;

    printf("\n========== 多条件筛选 ==========\n");
    printf("请添加筛选条件（可组合多个）：\n");
    printf("  1. 课程名称（模糊匹配）\n");
    printf("  2. 选课学期（精确匹配，如 2024-02）\n");
    printf("  3. 成绩区间（如 60 80）\n");
    printf("  4. 学院（精确匹配）\n");
    printf("  0. 执行筛选\n");

    while (1) {
        printf("\n当前已添加 %d 个条件。请选择: ", cond_count);
        int choice;
        scanf("%d", &choice);
        getchar();

        if (choice == 0) break;
        if (cond_count >= 20) {
            printf("已达到最大条件数（20个）。\n");
            break;
        }

        FilterCond *c = &conds[cond_count];
        memset(c, 0, sizeof(FilterCond));

        switch (choice) {
            case 1:
                c->type = COND_COURSE_NAME;
                printf("请输入课程名称关键词: ");
                fgets(c->str_val, sizeof(c->str_val), stdin);
                c->str_val[strcspn(c->str_val, "\n")] = '\0';
                printf("? 已添加条件：课程名称 包含 \"%s\"\n", c->str_val);
                cond_count++;
                break;

            case 2:
                c->type = COND_SEMESTER;
                printf("请输入学期（格式 YYYY-MM，如 2024-02）: ");
                fgets(c->str_val, sizeof(c->str_val), stdin);
                c->str_val[strcspn(c->str_val, "\n")] = '\0';
                printf("? 已添加条件：学期 = \"%s\"\n", c->str_val);
                cond_count++;
                break;

            case 3:
                c->type = COND_SCORE_RANGE;
                printf("请输入成绩区间（如 60 80）: ");
                scanf("%d %d", &c->score_min, &c->score_max);
                getchar();
                if (c->score_min > c->score_max) {
                    int tmp = c->score_min;
                    c->score_min = c->score_max;
                    c->score_max = tmp;
                }
                printf("? 已添加条件：成绩 在 [%d, %d] 之间\n", c->score_min, c->score_max);
                cond_count++;
                break;

            case 4:
                c->type = COND_COLLEGE;
                printf("请输入学院名称: ");
                fgets(c->str_val, sizeof(c->str_val), stdin);
                c->str_val[strcspn(c->str_val, "\n")] = '\0';
                printf("? 已添加条件：学院 = \"%s\"\n", c->str_val);
                cond_count++;
                break;

            default:
                printf("无效选项，请重新选择。\n");
        }
    }

    if (cond_count == 0) {
        printf("未添加任何条件，取消筛选。\n");
        return;
    }

    printf("\n正在筛选...\n");
    StudentRecord **results = (StudentRecord**)malloc(record_list.size * sizeof(StudentRecord*));
    int result_count = 0;

    ListNode *cur = record_list.head;
    while (cur) {
        if (record_matches(cur->record, conds, cond_count)) {
            results[result_count++] = cur->record;
        }
        cur = cur->next;
    }

    if (result_count == 0) {
        printf("? 未找到满足条件的记录。\n");
        free(results);
        return;
    }

    qsort(results, result_count, sizeof(StudentRecord*), cmp_filter_result);

    printf("\n? 找到 %d 条记录：\n", result_count);
    printf("----------------------------------------------------------------------------------------------------\n");
    printf("%-12s | %-8s | %-16s | %-8s | %-20s | %4s | %-7s | %-10s | %s\n",
           "学号", "姓名", "学院", "课程号", "课程名称", "学分", "学期", "日期", "成绩");
    printf("----------------------------------------------------------------------------------------------------\n");
    for (int i = 0; i < result_count; i++) {
        print_record(results[i]);
    }
    printf("----------------------------------------------------------------------------------------------------\n");

    printf("\n是否导出到CSV文件？(Y/N): ");
    char confirm;
    scanf(" %c", &confirm);
    getchar();
    if (confirm == 'Y' || confirm == 'y') {
        export_filter_result(results, result_count);
    }

    free(results);
}

// 统计子函数前置声明
static void stat_course_enrollment(void);
static void stat_college_distribution(void);
static void stat_score_distribution(void);

// 7. 统计分析（任务4：至少完成3项）
void statistics() {
    if (record_list.size == 0) {
        printf("? 没有数据，请先加载或插入数据。\n");
        return;
    }

    printf("\n========== 统计分析 ==========\n");
    printf("请选择统计项目：\n");
    printf("  1. 每门课程的选课人数\n");
    printf("  2. 各学院选课人数分布\n");
    printf("  3. 成绩分布统计\n");
    printf("  0. 返回上级菜单\n");
    printf("请输入选项: ");

    int sub_choice;
    scanf("%d", &sub_choice);
    getchar(); // 清除回车

    switch (sub_choice) {
        case 1: stat_course_enrollment(); break;
        case 2: stat_college_distribution(); break;
        case 3: stat_score_distribution(); break;
        case 0: return;
        default: printf("无效选项。\n");
    }
}

// ----- 以下三个统计子函数（放在 statistics 函数上方或下方均可） -----

// 统计1：每门课程的选课人数
static void stat_course_enrollment() {
    // 使用简单的结构体数组来统计（最多假设100门不同课程，足够用）
    #define MAX_COURSES 100
    char course_names[MAX_COURSES][MAX_COURSE_NAME_LEN + 1];
    int counts[MAX_COURSES] = {0};
    int course_count = 0;

    ListNode *cur = record_list.head;
    while (cur) {
        char *cname = cur->record->course_name;
        // 查找是否已有该课程
        int found = 0;
        for (int i = 0; i < course_count; i++) {
            if (strcmp(course_names[i], cname) == 0) {
                counts[i]++;
                found = 1;
                break;
            }
        }
        if (!found && course_count < MAX_COURSES) {
            strcpy(course_names[course_count], cname);
            counts[course_count] = 1;
            course_count++;
        }
        cur = cur->next;
    }

    printf("\n=== 每门课程选课人数 ===\n");
    printf("%-20s %s\n", "课程名称", "选课人数");
    printf("----------------------------\n");
    for (int i = 0; i < course_count; i++) {
        printf("%-20s %d\n", course_names[i], counts[i]);
    }
    printf("共 %d 门课程。\n", course_count);
    #undef MAX_COURSES
}

// 统计2：各学院选课人数分布
static void stat_college_distribution() {
    #define MAX_COLLEGES 30
    char colleges[MAX_COLLEGES][MAX_COLLEGE_LEN + 1];
    int counts[MAX_COLLEGES] = {0};
    int college_count = 0;

    ListNode *cur = record_list.head;
    while (cur) {
        char *col = cur->record->college;
        int found = 0;
        for (int i = 0; i < college_count; i++) {
            if (strcmp(colleges[i], col) == 0) {
                counts[i]++;
                found = 1;
                break;
            }
        }
        if (!found && college_count < MAX_COLLEGES) {
            strcpy(colleges[college_count], col);
            counts[college_count] = 1;
            college_count++;
        }
        cur = cur->next;
    }

    printf("\n=== 各学院选课人数分布 ===\n");
    printf("%-30s %s\n", "学院", "选课人数");
    printf("--------------------------------\n");
    for (int i = 0; i < college_count; i++) {
        printf("%-30s %d\n", colleges[i], counts[i]);
    }
    printf("共 %d 个学院。\n", college_count);
    #undef MAX_COLLEGES
}

// 统计3：成绩分布统计（优秀/良好/中等/及格/不及格）
static void stat_score_distribution() {
    int excellent = 0, good = 0, medium = 0, pass = 0, fail = 0;

    ListNode *cur = record_list.head;
    while (cur) {
        int score = cur->record->score;
        if (score >= 90) excellent++;
        else if (score >= 80) good++;
        else if (score >= 70) medium++;
        else if (score >= 60) pass++;
        else fail++;
        cur = cur->next;
    }

    int total = record_list.size;
    printf("\n=== 成绩分布统计 ===\n");
    printf("等级\t分数段\t人数\t占比\n");
    printf("--------------------------------\n");
    printf("优秀\t90-100\t%d\t%.1f%%\n", excellent, (double)excellent/total*100);
    printf("良好\t80-89\t%d\t%.1f%%\n", good, (double)good/total*100);
    printf("中等\t70-79\t%d\t%.1f%%\n", medium, (double)medium/total*100);
    printf("及格\t60-69\t%d\t%.1f%%\n", pass, (double)pass/total*100);
    printf("不及格\t<60\t%d\t%.1f%%\n", fail, (double)fail/total*100);
    printf("--------------------------------\n");
    printf("合计\t\t%d\t100.0%%\n", total);
}

// 8. 批量删除过期记录（安全删除版）
void delete_old_records() {
    char base_date[] = "2023-09-01";
    printf("基准日期: 2026-09-01\n");
    printf("即将删除选课日期早于 %s 的过期记录。\n", base_date);

    // 第一遍遍历：统计要删除的数量，并收集主键（因为一边遍历一边删会断链）
    ListNode *cur = record_list.head;
    int delete_count = 0;
    // 为了简单，我们收集要删除的学号和课程号（最多假设1000条，足够用）
    char ids[1000][20];
    char cids[1000][20];
    int idx = 0;

    while (cur != NULL) {
        if (strcmp(cur->record->date, base_date) < 0) {
            strcpy(ids[idx], cur->record->id);
            strcpy(cids[idx], cur->record->course_id);
            idx++;
            delete_count++;
        }
        cur = cur->next;
    }

    if (delete_count == 0) {
        printf(" 没有找到需要删除的过期记录。\n");
        return;
    }

    printf("??  共找到 %d 条过期记录。确认删除？(输入 Y 确认，其他取消): ", delete_count);
    char confirm;
    scanf(" %c", &confirm);
    if (confirm != 'Y' && confirm != 'y') {
        printf(" 已取消删除操作。\n");
        return;
    }

    // 第二遍：根据收集的主键，从三种结构中全部删除
    for (int i = 0; i < delete_count; i++) {
        list_delete(&record_list, ids[i], cids[i]);
        int found = 0;
        avl_root = avl_delete(avl_root, ids[i], cids[i], &found);
        hash_delete(hash_table, ids[i], cids[i]);
    }

    printf(" 成功删除 %d 条过期记录。\n", delete_count);
    // 持久化保存（这里我们加在 main 里调用，但如果你在这里加也行）
    // 注意：我们需要在 main 的调用处加，但如果在这里加，需要包含头文件或声明。
    // 为了省事，我把保存操作放到 main 的 case 8 里去做，下面会说明。
}

// 9. 性能测试


int main() {
    list_init(&record_list);
    avl_root = avl_create();
    hash_table = hash_create(1009);

    load_data_from_csv("../data/records.csv", &record_list, &avl_root, hash_table);

    int choice;
    do {
        printf("\n========== 校园选课记录管理系统 ==========\n");
        printf("1. 插入记录\n");
        printf("2. 删除记录\n");
        printf("3. 修改成绩\n");
        printf("4. 查找记录\n");
        printf("5. 显示所有记录\n");
        printf("6. 筛选与排序\n");
        printf("7. 统计分析\n");
        printf("8. 删除过期记录\n");
        printf("9. 性能对比测试\n");
        printf("10. 生成测试数据集 (120/1020/10020条)\n");
        printf("0. 退出\n");
        printf("请选择: ");
        scanf("%d", &choice);
        getchar();
        switch (choice) {
            case 1: insert_record(); break;
            case 2: delete_record(); break;
            case 3: modify_record(); break;
            case 4: search_record(); break;
            case 5: show_all(); break;
            case 6: filter_and_sort(); break;
            case 7: statistics(); break;
            case 8:
                delete_old_records();
                save_to_csv("../data/records.csv", &record_list); // 删除后立刻存盘
                break;
            case 9: performance_test(); break;
            case 10:
                generate_dataset("../data/records_120.csv", 120);
                generate_dataset("../data/records_1020.csv", 1020);
                generate_dataset("../data/records_10020.csv", 10020);
                printf("? 三个测试数据集已生成到 ../data/ 目录！\n");
                break;
            case 0: break;
            default: printf("无效选项。\n");
        }
    } while (choice != 0);

    list_destroy(&record_list);
    avl_destroy(avl_root);
    hash_destroy(hash_table);
    return 0;
}