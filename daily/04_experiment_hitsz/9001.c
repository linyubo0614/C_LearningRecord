// 模拟下载排队：高等级优先，同等级按到达顺序处理。
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 用户节点定义
typedef struct Node {
    char name[50];
    int level; // 1=普通, 2=VIP, 3=SVIP
    struct Node* next;
} Node;

// 队列结构体
typedef struct Queue {
    // front 指向排在最前的人，rear 指向最后的人。一个人都没有时，两者都为空。
    Node* front;
    Node* rear;
} Queue;

// 初始化队列
// 参数：q-队列
void initQueue(Queue* q) {
    // TODO：完成队列初始化代码，队头用front,队尾用rear表示
    q->rear=NULL;
    q->front=NULL;
}

// 创建节点
Node* createNode(const char* name, int level) {
    // 为新用户单独申请一节节点，把名字复制进去，再标记它暂时没有下一位。
    Node* newNode = (Node*)malloc(sizeof(Node));
    strcpy(newNode->name, name);
    newNode->level = level;
    newNode->next = NULL;
    return newNode;
}

// Request操作：入队（带优先级插入）
// 参数：q-队列，name-用户名，level-等级
void request(Queue* q, const char* name, int level) {
    Node* newNode = createNode(name, level);
    // 队列为空，直接加入
    if (q->front == NULL) {
        // TODO：完成队列为空的逻辑
        q->front=newNode;
        q->rear=newNode;
        return;
    }
    // 插入逻辑：高等级插在低等级用户前面，同等级则排在后面
    // curr 寻找第一个应排在新用户后面的人，prev 始终跟在 curr 前面，记住插入点前的节点。
    Node* prev=NULL;
    Node* curr=q->front;
    // 不断向后检索，直到队尾或者直到要插入的节点的level大于curr指向的节点
    // 停止时要么在对头，要么在队尾，要么在prev和curr之间
    // 遇到更高等级或同等级的人就继续往后走。因此后来的人会排在同等级旧用户之后。
    while(curr!=NULL && newNode->level <= curr->level)
    {
        prev=curr;
        curr=curr->next;
    }
    // 第1种情况：如果 prev 为空，插入点在最前面。让新节点连到旧队首，再把队首指向自己。
    if(prev==NULL)
    {
        newNode->next=curr;
        q->front=newNode;
    }
    // 第2种情况：如果走到 curr 为空，说明应该加在最后。把旧尾节点的 next 连过来，再移动队尾。
    else if(curr==NULL)
    {
        prev->next=newNode;
        q->rear=newNode;
    }
    // 第3种情况：
    else
    {
        prev->next=newNode;
        newNode->next=curr;
    }
    return ;
}

// Download操作：输出队首元素，并删除该元素
// 参数：q-队列
void download(Queue* q) {
    if (q->front == NULL) {
        printf("队列为空，没有可下载的任务。\n");
        return;
    }
    // 先留好旧队首的地址以便打印和释放，再让队首移到下一人。
    Node* temp = q->front;
    printf("下载中：%s (level=%d)\n", temp->name, temp->level);
    //TODO：继续完成删除队首元素的逻辑
    q->front=q->front->next;
    if(q->front==NULL)
    {
        q->rear=NULL;
    }
    free(temp);
}

// Remove操作：删除指定用户
// 参数：q-队列，name-用户名
void removeUser(Queue* q, const char* name) {
    if (q->front == NULL) {
        printf("队列为空，无法删除。\n");
        return;
    }
    Node* prev = NULL;
    Node* curr = q->front;
    // 这里最后找到的时候，目标节点被curr指向
    // strcmp 返回 0 才表示姓名相同。退出搜索时，curr 要么指向第一个同名的人，要么为空。
    while (curr != NULL && strcmp(curr->name, name) != 0) {
        // TODO：请完善寻找指定用户位置的逻辑
        prev=curr;
        curr=curr->next;
    }
    if (curr == NULL) {
        printf("未找到用户：%s\n", name);
        return;
    }
    // 删除指定用户，注意考虑队头和队尾的情况
    // TODO：请完善该部分代码
    // 删队首时移动 front。删队尾时移动 rear。删中间时让前一位直接连到后一位。
    // 删掉队首
    if(prev==NULL)
    {
        q->front=q->front->next;
        if(q->front==NULL)
        {
            q->rear=NULL;
        }
    }
    // 删掉队尾
    else if(curr->next==NULL)
    {
        prev->next=NULL;
        q->rear=prev;
    }
    else
    {
        prev->next=curr->next;
    }

    free(curr);
    printf("已删除用户：%s\n", name);
}

// Display操作：显示队列
// 参数：q-队列
void display(Queue* q) {
    if (q->front == NULL) {
        printf("当前队列为空。\n");
        return;
    }
    Node* curr = q->front;
    printf("当前下载队列：\n");
    // 沿 next 从队首走到队尾。只读取并打印节点的信息，排队顺序不受影响。
    while (curr != NULL) {
        printf("用户名: %-10s | level: %d\n", curr->name, curr->level);
        // TODO：请完善剩余代码逻辑
        // 指针向后移动就行
        curr=curr->next;
    }
}

// 主函数：模拟操作命令
int main() {
    Queue q;
    initQueue(&q);

    char command[50];
    char name[50];
    int level;
    printf("=== 某度网盘下载调度系统 ===\n"); 
    printf("支持命令：Request 用户名 level | Download | Remove 用户名 | Display | Exit\n");
    printf("请输入命令：\n");
    while (1) {
        // 先读命令名，识别后再按命令决定是否还要读姓名和等级。
        scanf("%s", command);
        if (strcmp(command, "Request") == 0) {
            scanf("%s %d", name, &level);
            // 完善用户等级判断逻辑，当出现无效用户等级时，输出：“无效的用户等级，请输入 1（普通） 2（VIP） 3（SVIP）。”，然后换行。
            // TODO：
            if(level!=1 && level!=2 && level!=3)
            {
                printf("无效的用户等级，请输入 1（普通） 2（VIP） 3（SVIP）。\n");
                continue;
            }
            // 带着优先级插入
            request(&q, name, level);
            printf("用户 %s (level=%d) 已加入队列。\n", name, level);

        } 
        else if (strcmp(command, "Download") == 0) 
        {
            download(&q);

        } else if (strcmp(command, "Remove") == 0) {
            scanf("%s", name);
            removeUser(&q, name);

        } else if (strcmp(command, "Display") == 0) {
            display(&q);

        } else if (strcmp(command, "Exit") == 0) {
            printf("程序已退出。\n");
            break;
        } 
        // 完善代码逻辑，当输入无效命令时，请输出“无效命令，请重新输入。”，然后换行
        // TODO：
        else
        {
            printf("无效命令，请重新输入。\n");
        }
    }

    return 0;
}