#ifndef LIBRARY_KABAN_H
#define LIBRARY_KABAN_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

/* * 为什么 Items 需要 next 和 prev？
 * 作业要求每个列表包含多个 item
 * 使用双向链表是为了在执行删除中间某个事项时，
 * 可以直接通过 prev 指针找到前驱节点重新连接，而不需要从头遍历整个列表。
 */
struct Items {
    char name[MAX];
    struct Items *next; 
    struct Items *prev; 
};

/* * 为什么 Board 结构体这样设计？
 * 1. lists[MAX] 存储当前列的名字（例如 "Todo:"）。
 * 2. nextName 和 lastName 构成了看板的“列链表” 
 * 3. CorrespondingItems 是这一列的入口，指向该列下属的事项链表 
 * 4. numLists 虽是冗余，但保留它可方便快速记录当前看板总共有多少列。
 */
struct Board {
    char lists[MAX]; 
    struct Board *nextName; 
    struct Board *lastName; 
    struct Items *CorrespondingItems; 
};

// --- Partner B 的职能接口 ---

/* * LoadBoard 使用二级指针 (Board **head) 的原因：
 * 当从空文件加载时，我们需要修改 main 函数中头指针的指向。
 * 传递二级指针允许我们在函数内部修改外部指针的地址 
 */
void LoadBoard(struct Board **head, char *filename);

/* * EditBoard 负责列表层级的增删改
 * 删除列表时，你必须递归释放该列表下所有 Items 的内存，防止内存泄漏。
 */
void EditBoard(struct Board **head);

struct Items* FindItems(struct Items* head, char* targetName);

/* * SaveBoard 将内存中的链表结构序列化为磁盘文件 
 * 建议保存格式：先存列表名，紧接着存该列表下的所有事项，最后加一个结束符。
 */
void SaveBoard(struct Board *head, char *filename);

void PrintAsciiArt(); // 作业要求的加分项 

// --- Partner A 的职能接口 ---

void PrintMenu(); // 基础菜单显示
void DisplayBoard(struct Board *head); // 遍历链表并打印内容
void EditItem(struct Board *head); // 定位到具体 Board 后操作其 Items 链表

struct Board* PredefinedBoard();
struct Board* createBoard(char* name);
struct Items* createItem(char* name);

#endif
