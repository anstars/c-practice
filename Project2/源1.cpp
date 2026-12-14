#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>

#define MAX 100

/* ============================================================
 * 数据结构定义
 * ============================================================ */

struct student
{
    int id;
    float score;
    char name[20];
};

struct scorelist
{
    struct student data[MAX];
    int length;
};

/* ============================================================
 * 一、查找类
 * ============================================================ */

/* 1. 按学号查找，返回下标，找不到返回 -1 */
int findById(struct scorelist *L, int id)
{
    int i;

    for (i = 0; i < L->length; i++) {
        if (L->data[i].id == id) {
            return i;
        }
    }
    return -1;
}

/* 2. 按姓名查找，返回下标，找不到返回 -1 */
int findByName(struct scorelist *L, const char *name)
{
    int i;

    for (i = 0; i < L->length; i++) {
        if (strcmp(L->data[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

/* 3. 找成绩最高的人，返回下标 */
int findMaxScoreIdx(struct scorelist *L)
{
    int i;
    int m = 0;

    for (i = 1; i < L->length; i++) {
        if (L->data[i].score > L->data[m].score) {
            m = i;
        }
    }
    return m;
}

/* 4. 在 int 数组里按值查找，返回下标，找不到返回 -1 */
int locate(int a[], int n, int x)
{
    int i;

    for (i = 0; i < n; i++) {
        if (a[i] == x) {
            return i;
        }
    }
    return -1;
}

/* ============================================================
 * 二、增删类
 * ============================================================ */

/* 5. 在末尾添加，成功返回 1，表满返回 0 */
int addStudent(struct scorelist *L, int id, float score, const char *name)
{
    int j;

    if (L->length >= MAX) {
        return 0;
    }

    j = L->length;          /* 下一个空位 */

    L->data[j].id = id;
    L->data[j].score = score;
    strcpy(L->data[j].name, name);

    L->length++;

    return 1;
}

/* 6. 在位置 i 插入（从后往前挪），成功返回 1 */
int insert(struct scorelist *L, int i, int id, float score, const char *name)
{
    int j;

    if (i < 0 || i > L->length) {       /* 注意是 > ，因为可以插在末尾 */
        return 0;
    }
    if (L->length >= MAX) {
        return 0;
    }

    /* 从后往前挪，腾出位置 i */
    for (j = L->length - 1; j >= i; j--) {
        L->data[j + 1] = L->data[j];
    }

    L->data[i].id = id;
    L->data[i].score = score;
    strcpy(L->data[i].name, name);

    L->length++;

    return 1;
}

/* 7. 删除位置 i（从前往后挪），成功返回 1 */
int deleteAt(struct scorelist *L, int i)
{
    int j;

    if (i < 0 || i >= L->length) {      /* 注意是 >= ，因为没有 length 号元素 */
        return 0;
    }

    for (j = i + 1; j < L->length; j++) {
        L->data[j - 1] = L->data[j];
    }

    L->length--;

    return 1;
}

/* 8. 按学号删除：先找下标，再删 */
int deleteById(struct scorelist *L, int id)
{
    int idx;

    idx = findById(L, id);

    if (idx == -1) {
        return 0;
    }

    return deleteAt(L, idx);            /* 复用 deleteAt */
}

/* ============================================================
 * 三、统计类
 * ============================================================ */

/* 9. 求平均分，空表返回 0 */
float averageScore(struct scorelist *L)
{
    int i;
    float sum = 0;

    if (L->length == 0) {
        return 0;
    }

    for (i = 0; i < L->length; i++) {
        sum = sum + L->data[i].score;
    }

    return sum / L->length;
}

/* ============================================================
 * 四、辅助：打印整个表
 * ============================================================ */

void printList(struct scorelist *L)
{
    int i;

    printf("[%d 人] ", L->length);
    for (i = 0; i < L->length; i++) {
        printf("%d/%s/%.1f  ",
               L->data[i].id,
               L->data[i].name,
               L->data[i].score);
    }
    printf("\n");
}

/* ============================================================
 * 五、测试
 * ============================================================ */

int main()
{
    struct scorelist L;
    int idx;

    L.length = 0;

    printf("========== 初始状态 ==========\n");
    printList(&L);
    printf("平均分: %.2f\n\n", averageScore(&L));

    printf("========== 5. addStudent ==========\n");
    addStudent(&L, 1001, 85.5, "张三");
    addStudent(&L, 1002, 92.0, "李四");
    addStudent(&L, 1003, 88.5, "王五");
    printList(&L);
    printf("平均分: %.2f\n\n", averageScore(&L));

    printf("========== 1. findById ==========\n");
    printf("找 1002  ->  下标 %d\n", findById(&L, 1002));
    printf("找 9999  ->  下标 %d\n\n", findById(&L, 9999));

    printf("========== 2. findByName ==========\n");
    printf("找\"李四\"  ->  下标 %d\n", findByName(&L, "李四"));
    printf("找\"赵六\"  ->  下标 %d\n\n", findByName(&L, "赵六"));

    printf("========== 3. findMaxScoreIdx ==========\n");
    idx = findMaxScoreIdx(&L);
    printf("最高分是 %s，%.1f 分，下标 %d\n\n",
           L.data[idx].name, L.data[idx].score, idx);

    printf("========== 6. insert（在下标 1 插入）==========\n");
    insert(&L, 1, 1004, 78.0, "赵六");
    printList(&L);
    printf("\n");

    printf("========== 7. deleteAt（删下标 1）==========\n");
    deleteAt(&L, 1);
    printList(&L);
    printf("\n");

    printf("========== 8. deleteById（删学号 1003）==========\n");
    deleteById(&L, 1003);
    printList(&L);
    printf("\n");

    printf("========== 4. locate（int 数组）==========\n");
    {
        int a[5] = { 10, 20, 30, 40, 50 };
        printf("找 30  ->  下标 %d\n", locate(a, 5, 30));
        printf("找 99  ->  下标 %d\n", locate(a, 5, 99));
    }

    return 0;
}
