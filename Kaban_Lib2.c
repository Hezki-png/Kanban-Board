#include "Kaban_Lib2.h"

// ==========================================
// Partner A's Implementation 
// ==========================================

// 功能: 打印菜单 
void PrintMenu() {
    printf("\n--- MENU ---\n");
    printf("1. Display Board\n2. Load Board\n3. Edit Item\n4. Edit Board\n5. Save Board\n6. Quit\n");
    printf("Choice: ");
}

// Helper function to create a new item
struct Items* createItem(char* name) {
    struct Items* newItem = (struct Items*)malloc(sizeof(struct Items));
    if (newItem != NULL) {
        strcpy(newItem->name, name);
        newItem->next = NULL; 
        newItem->prev = NULL; 
    }
    return newItem;
}

// Helper function to create a new board (column)
struct Board* createBoard(char* name) {
    struct Board* newBoard = (struct Board*)malloc(sizeof(struct Board));
    if (newBoard != NULL) {
        strcpy(newBoard->lists, name);
        newBoard->nextName = NULL;
        newBoard->lastName = NULL;
        newBoard->CorrespondingItems = NULL;
    }
    return newBoard;
}

struct Items* FindItems(struct Items* head, char* targetName) {
    struct Items* current = head;
    while (current != NULL && strcmp(current->name, targetName) != 0) {
        current = current->next;
    }
    return current;
}

struct Board* FindList(struct Board* head, char* targetName) {
    struct Board* current = head;
    /* 老师的代码原文: while((current!=NULL) && (current->vehicleID < searchID)) */
    while (current != NULL && strcmp(current->lists, targetName) != 0) {
        current = current->nextName;
    }
    return current;
}

// Function to generate the predefined board
struct Board* PredefinedBoard() {
    // 1. Create the Board columns
    struct Board* Board1 = createBoard("Nick:");
    struct Board* Board2 = createBoard("Tim:");
    struct Board* Board3 = createBoard("Dante:");
    struct Board* Board4 = createBoard("Abey:");

    //Linking the board together 
    Board1->nextName = Board2; //The next board of Board 1 is Board 2
                                //The previous board of Board 1 is already NULL
    
    Board2->lastName = Board1; //The previous board of Board 2 is Board 1
    Board2->nextName = Board3; //The next board of Board 2 is Board 3
    
    Board3->lastName = Board2; //The previous board of Board 3 is Board 2
    Board3->nextName = Board4; //the next board of Board 3 is Board 4
    
    Board4->lastName = Board3; // The previous board of Board 4 is Board 3
                                //The next board of Board 4 is already NULL

    // Items to Nick's board
    Board1->CorrespondingItems = createItem("3070 RTX");

    // Items to Tim's board
    Board2->CorrespondingItems = createItem("Oculus Quest 2");

    // Dante's items  -- set prev pointer on chained item
    Board3->CorrespondingItems = createItem("Oculus Quest 1");
    Board3->CorrespondingItems->next = createItem("3070 RTX");
    Board3->CorrespondingItems->next->prev = Board3->CorrespondingItems; 
 
    // Abey's items  -- set prev pointer on chained item
    Board4->CorrespondingItems = createItem("Oculus Pro");
    Board4->CorrespondingItems->next = createItem("Oculus Quest 1");
    Board4->CorrespondingItems->next->prev = Board4->CorrespondingItems; 

    return Board1; // Return the address of the head
}

// 功能 1: 显示看板 
void DisplayBoard(struct Board* currentBoard) {
    if (currentBoard == NULL) {
        printf("The board is empty\n");
        return;
    }
    
    while (currentBoard != NULL) { //If thecurrent board in not empty or at the end, then continue iterating onto the next board
        printf("%s\n", currentBoard->lists); // Print the board name
        
        if (currentBoard->CorrespondingItems == NULL) {
            printf("      No items on this board\n");
        } else {
            struct Items* currentItem = currentBoard->CorrespondingItems; 
            while (currentItem != NULL) { //If the current item is not empty or at the end, then continue iterating onto the next item
                printf("      - %s\n", currentItem->name); //Print the item name
                currentItem = currentItem->next; // Move to the next item in the linked list of items for the current board
            }
        }
        // Move to the next board in the doubly linked list
        currentBoard = currentBoard->nextName; 
    }
}

// 功能 3: 编辑具体事项 
void EditItem(struct Board *head) {
    printf("Enter the board name to edit: ");
    int choice;
    char boardName[MAX];
    char itemName[MAX], newName[MAX];

    scanf("%s", boardName);
    struct Board* targetList = FindList(head, boardName);

    if(targetList != NULL)
    {
        printf("1. Edit an item   2. Add a new item   3. Delete an item   4. Return to main menu\nChoice: ");
        scanf(" %d", &choice);
        while (getchar() != '\n'); // Clear the input buffer, so fgets can work properly
        if(choice == 1)
        {
            printf("\nEnter the name of the item to edit:");
            fgets(itemName, MAX, stdin); // itemName variable to store item name
            itemName[strcspn(itemName, "\n")] = '\0'; // Remove newline character
            struct Items* Itemhead = targetList->CorrespondingItems; // Get the head of the items list for the target board
            struct Items* targetItem = FindItems(Itemhead, itemName);
            if (targetItem != NULL)
            {
                printf("Enter the new name for the item: ");
                fgets(newName, MAX, stdin); // newName variable to store the new    item name
                newName[strcspn(newName, "\n")] = '\0'; // Remove newline character
                strcpy(targetItem->name, newName); // Update the item name
            }
            else
            {
                printf("Can't find item\n");
                return;
            }
        }
        else if(choice == 2)
        {
            struct Items* newItem = (struct Items*) malloc(sizeof (struct Items)); //Clear space in memory for the new item
            newItem->next = NULL; // Set the next pointer of the new item to NULL
            newItem->prev = NULL; // Set the prev pointer of the new item to NULL
            printf("Enter the name of the new item: ");
            fgets(newName, MAX, stdin); // newName variable to store the new item name
            newName[strcspn(newName, "\n")] = '\0'; // Remove newline character
            strcpy(newItem->name, newName); // Update the item name
            if(targetList->CorrespondingItems == NULL)
            {
                targetList->CorrespondingItems = newItem;
            }
            else
            {
                struct Items* currentItem = targetList->CorrespondingItems;
                while(currentItem->next != NULL)
                {
                    currentItem = currentItem->next;
                }
                currentItem->next = newItem;
                newItem->prev = currentItem; // Set the prev pointer for the new item
            }
        }
        else if(choice == 3)
        {
            printf("Enter the name of the item to delete: ");
            {
                fgets(itemName, MAX, stdin); // itemName variable to store item name
                itemName[strcspn(itemName, "\n")] = '\0'; // Remove newline character
                struct Items* Itemhead = targetList->CorrespondingItems; // Get the head of the items list for the target board
                struct Items* delItem = FindItems(Itemhead, itemName);
                if(delItem != NULL)
                {
                    if (delItem->prev != NULL)
                        delItem->prev->next = delItem->next;
                    else
                        targetList->CorrespondingItems = delItem->next; // correct: deleting the head

                    if (delItem->next != NULL)
                        delItem->next->prev = delItem->prev;

                    free(delItem);
                    printf("Successful Delete");
                }
                else
                {
                    printf("Item not found");
                }


            }
        }
        else if(choice == 4)
        {
            return;
        }

        else
        {
            printf("Invalid choice.\n");
            return;
        }
    }
    else
    {
        printf("Can't find list\n");
        return;
    }

}

// ==========================================
// Partner B's Implementation
// ==========================================

// --- 5分加分项: ASCII Art ---
void PrintAsciiArt() {
    printf("====================================================================\n");
    printf("  ____   __   __   _  __      _     _   _   ____      _     _    _ \n");
    printf(" | __ )  \\ \\ / /  | |/ /     / \\   | \\ | | | __ )    / \\   | \\  | |\n");
    printf(" |  _ \\   \\ V /   | ' /     / _ \\  |  \\| | |  _ \\   / _ \\  |  \\ | |\n");
    printf(" | |_) |   | |    | .  \\   / ___ \\ | |\\  | | |_) | / ___ \\ | |\\   |\n");
    printf(" |____/    |_|    |_|\\_ \\ /_/   \\_\\|_| \\_| |____/ /_/   \\_\\|_| \\_ |\n");
    printf("====================================================================\n");
    printf("                       BY KANBAN                          \n\n");
}

// --- 功能 4: Edit Board (修改看板/列表管理) ---
/* 参考老师的 Car *ScanList(Car *head, int searchID) 逻辑
struct Board* FindList(struct Board* head, char* targetName) {
    struct Board* current = head;
    // 老师的代码原文: while((current!=NULL) && (current->vehicleID < searchID)) 
    while (current != NULL && strcmp(current->lists, targetName) != 0) {
        current = current->nextName;
    }
    return current;
} 
*/


void EditBoard(struct Board **head) {
    int choice;
    char name[MAX];
    printf("\n1. Add List  2. Rename List  3. Delete List\nChoice: ");
    scanf(" %d", &choice);

    if (choice == 1) { // Add List
        /* 老师的代码原文: Car * newNode = (Car*) malloc(sizeof(Car)); */
        struct Board *newBoard = (struct Board*)malloc(sizeof(struct Board));
        printf("Enter new list name: ");
        scanf("%s", newBoard->lists);
        newBoard->CorrespondingItems = NULL;
        newBoard->nextName = NULL;
        newBoard->lastName = NULL;

        if (*head == NULL) {
            *head = newBoard;
        } else {
            struct Board *temp = *head;
            while (temp->nextName != NULL) temp = temp->nextName;
            /* 建立双向链接 */
            temp->nextName = newBoard;
            newBoard->lastName = temp; 
        }
    } 

    else if (choice == 2) { // 重命名逻辑
        printf("Enter list name to rename: ");
        scanf("%s", name);
        struct Board* target = FindList(*head, name);
        if (target) {
            printf("Enter new name: ");
            scanf("%s", target->lists);
        } else printf("Not found.\n");
    }

    else if (choice == 3) { // Delete List
        printf("Enter list name to delete: ");
        scanf("%s", name);
        struct Board* delNode = FindList(*head, name);

        if (delNode != NULL) {
            // --- 新增：深度清理该列表下的所有 Items ---
            struct Items* currI = delNode->CorrespondingItems;
            while (currI != NULL) {
                struct Items* tempI = currI;
                currI = currI->next; // 先记住下一个，再删当前的
                free(tempI);         // 释放 Item 内存
            }
            // ------------以下是原有的board删除逻辑------------
            /* 老师的代码原文: prevNode->next = delNode->next; */
            // 双向链表删除逻辑
            if (delNode->lastName != NULL) 
                delNode->lastName->nextName = delNode->nextName;
            if (delNode->nextName != NULL) 
                delNode->nextName->lastName = delNode->lastName;
            
            if (delNode == *head) *head = delNode->nextName;

            /* 老师的代码原文: free(delNode); */
            free(delNode);//最后释放柜子本身
            printf("Deleted.\n");
        } else {
            printf("Not found.\n");
        }
    }
}

// --- 功能 5: Save Board ---
// 参考老师的 fputs("Hello World", fp) 逻辑
void SaveBoard(struct Board *head, char *filename) {
    /* 老师的代码原文: fp = fopen("myfile.txt","rw"); */
    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        perror("Could not save file");
        return;
    }

    struct Board *currB = head;
    while (currB != NULL) {
        // fprintf 是更灵活的 fputs,模仿老师的 fputs 逻辑存储列表名
        char buffer[MAX + 10];
        sprintf(buffer, "L:%s\n", currB->lists);
        fputs(buffer, fp);

        // --- 预留给 Partner A 的 Items 保存位置 ---
        // 逻辑：如果 currB->CorrespondingItems != NULL，就在这里写个循环存 Item

        // --- 新增：保存该列表下的所有具体事项 (Items) ---
        // 搭档还没写完添加功能，这段也可以放这
        struct Items *currI = currB->CorrespondingItems; // 获取这个列表下挂着的第一个事项
        while (currI != NULL) {
            char itemBuffer[MAX + 10];
            // 我们约定用 I: 代表 Item，方便 LoadBoard 区分
            sprintf(itemBuffer, "I:%s\n", currI->name); 
            fputs(itemBuffer, fp);
            currI = currI->next; // 移动到下一个事项
        }
        currB = currB->nextName; 
    }
    /* 老师的代码原文: fclose(fp); */
    fclose(fp);
    printf("Saved successfully to %s.\n", filename);
}

// --- 功能 2: Load Board ---
// 参考老师的 while ( fgets( weatherArr[lineNum], ... ) != NULL ) 逻辑
void LoadBoard(struct Board **head, char *filename) {
    /* 模仿老师的 fp = fopen("weather.txt", "r+") */
    FILE *fp = fopen(filename, "r");
    /* 老师的代码原文: if (fp == NULL ){ perror ("Error opening file"); } */
    if (fp == NULL) {
        perror("Error opening board file");
        return;
    }

    /* 2. 重置当前看板，准备重新加载 */
    *head = NULL;
    char line[MAX];
    struct Board *last = NULL;

    /* 3. 模仿老师的 while (fgets(...) != NULL) 逻辑 */
    while (fgets(line, MAX, fp) != NULL) {
        line[strcspn(line, "\n")] = 0; // 去掉换行符
        if (strncmp(line, "L:", 2) == 0) {
            /* 4. 模仿老师的 malloc 逻辑: last = malloc (sizeof (chain)); */
            struct Board *newBoard = (struct Board*)malloc(sizeof(struct Board));
            if (newBoard == NULL) break;

            // 填充数据
            strcpy(newBoard->lists, line + 2); 
            newBoard->nextName = NULL;
            newBoard->lastName = NULL;
            newBoard->CorrespondingItems = NULL;

            /* 5. 模仿老师链表链接逻辑: if(i==0) first=last; else curr->next=last; */
            if (*head == NULL) {
                *head = newBoard; // 第一次读取，设为头
            } else {
                last->nextName = newBoard;
                newBoard->lastName = last; // 我们是双向链表，多这一步
            }
            last = newBoard;
        }
        // --- 新增：加载该列表下的所有具体事项 (Items) ---
        else if (strncmp(line, "I:", 2) == 0 && last != NULL) {
            struct Items *newItem = (struct Items*)malloc(sizeof(struct Items));
            strcpy(newItem->name, line + 2);

            // 关键：连上 next 和 prev 指针
            newItem->next = last->CorrespondingItems;
            newItem->prev = NULL; // 新头节点的 prev 是 NULL
            
            if (last->CorrespondingItems != NULL) {
                last->CorrespondingItems->prev = newItem; // 旧头节点指向新头节点
            }
            last->CorrespondingItems = newItem;
        }
    }
    fclose(fp);
    printf("Board loaded from %s\n", filename);
}
