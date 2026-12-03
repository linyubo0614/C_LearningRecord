// 用栈检查括号配对；进阶版本还会跳过双引号内的内容。
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 栈元素：存储括号类型（{/}/[/]）和所在索引（便于报错定位）
typedef struct {
    char bracket;  // 括号字符
    int position;  // 括号在JSON字符串中的位置（从0开始）
} StackElem;

// 栈结构体（动态扩容，避免固定容量限制）
// top 指向最后入栈的位置，-1 表示栈为空。
typedef struct {
    StackElem* data;     // 栈数据数组
    int top;             // 栈顶指针（-1表示空栈）
    int capacity;        // 当前栈容量
    int max_capacity;    // 最大容量
} Stack;

// 栈操作结果枚举（增强健壮性）
typedef enum {
    STACK_OK,           // 操作成功
    STACK_EMPTY,        // 栈空（弹栈/取栈顶失败）
    STACK_FULL,         // 栈满（压栈失败）
    STACK_MEM_ERR       // 内存分配失败
} StackResult;

int stackIsEmpty(const Stack* stack);

// ----------------------------// 学生需实现的栈接口// ----------------------------
// 1. 初始化栈（指定初始容量和最大容量）
StackResult stackInit(Stack* stack, int init_capacity, int max_capacity){
    // 学生实现：
    // 步骤1：检查init_capacity和max_capacity合法性（init <= max，且均>0）
    // 步骤2：为stack->data分配内存（malloc）
    // 步骤3：初始化top=-1，capacity=init_capacity，max_capacity=max_capacity
    // 步骤4：返回对应结果（STACK_OK/STACK_MEM_ERR）
    // 栈需要一个正的初始容量，最大容量至少和它一样大。参数不满足时不分配内存。

    // 检查
    if((init_capacity > max_capacity) || init_capacity <=0 || max_capacity <=0)
    {
        return STACK_MEM_ERR;
    }

    // 分配内存，
    stack->data=malloc(init_capacity*sizeof(StackElem));
    if (stack->data == NULL)
    {
        return STACK_MEM_ERR;
    }

    // 初始化
    stack->top=-1;
    stack->capacity=init_capacity;
    stack->max_capacity=max_capacity;

    return STACK_OK;
}

// 2. 压栈（将数据存入栈）
StackResult stackPush(Stack *stack, char bracket, int position)
{
    // 学生实现：
    // 步骤1：检查栈是否满（top+1 == capacity），若满则尝试扩容（需不超过max_capacity）
    // 步骤2：扩容失败返回STACK_FULL，成功则更新capacity
    // 步骤3：栈顶指针+1，存入bracket和position
    // 步骤4：返回STACK_OK
    // top + 1 是下一格的位置。如果已经达到当前容量，先尝试把数组扩大。

    // 如果满了才先扩容再进行后续操作
    if ((stack->top + 1) >= stack->capacity)
    {
        // 已达最大容量,无法扩容
        if (stack->capacity >= stack->max_capacity)
        {
            return STACK_FULL;
        }
        // 还没满，尝试扩容
        // 每次只多申请一格
        int new_capacity=stack->capacity+1;
        // 限幅，无法超过最大容量
        if (new_capacity > stack->max_capacity) 
        {
            new_capacity = stack->max_capacity;
        }
        // 用 result 暂存新地址。保证realloc 失败时旧地址仍能用
        StackElem *result =realloc(stack->data,new_capacity * sizeof(StackElem));
        if(result==NULL)
        {
            return STACK_MEM_ERR;
        }

        stack->data = result; // 接回新指针
        stack->capacity = new_capacity; // 更新容量
    }

    // 没有满的话，栈顶指针+1，同时存入新元素
    stack->top++;
    stack->data[stack->top].bracket = bracket;
    stack->data[stack->top].position = position;

    return STACK_OK;
}
// 3. 弹栈（取出栈顶元素，通过elem输出）
StackResult stackPop(Stack* stack, StackElem* elem)
{
    // 学生实现：
    // 步骤1：检查栈是否空（stackIsEmpty），空则返回STACK_EMPTY
    // 步骤2：将栈顶元素赋值给elem（bracket和position）
    // 步骤3：栈顶指针-1
    // 步骤4：返回STACK_OK
    // 空栈没有可取元素。非空时先把最上面的元素交给调用方，再把 top 减 1。
    if(stackIsEmpty(stack))
    {
        return STACK_EMPTY;
    }
    // 如果没有空的话，取出栈顶数据，同时栈顶指针递减
    *elem=stack->data[stack->top];
    stack->top--;
    return STACK_OK;
}
// 4. 查看栈顶
StackResult stackPeek(Stack* stack, StackElem* elem) {
    // 学生实现：
    // 步骤1：检查栈是否空（stackIsEmpty），空则返回STACK_EMPTY
    // 步骤2：将栈顶元素赋值给elem（bracket和position）
    // 步骤3：返回STACK_OK
    if(stackIsEmpty(stack))
    {
        return STACK_EMPTY;
    }
    // 与弹栈的区别是不用将指针递减
    *elem=stack->data[stack->top];
    return STACK_OK;

}

// 5. 判空（返回1表示空，0表示非空）
int stackIsEmpty(const Stack* stack){
    // 学生实现：返回stack->top == -1 ? 1 : 0
    // 看一下top是不是-1就行
    return stack->top==-1?1:0;
}

// 6. 销毁栈（释放内存）
void stackDestroy(Stack* stack) {
    // 学生实现：释放stack->data的内存，重置top=-1、capacity=0
    free(stack->data);
    stack->top=-1;
    stack->capacity=0;
}


// 辅助函数
// 判断是否为左括号
int isLeftBracket(char ch) {
    return ch == '{' || ch == '[';
}
// 判断是否为右括号
int isRightBracket(char ch) {
    return ch == '}' || ch == ']';
}
// 判断括号是否匹配
int isBracketMatch(char left, char right) {
    return (left == '{' && right == '}') || (left == '[' && right == ']');
}


// 栈基础版本实现
int jsonBracketCheckBasic(const char *json_str) {
    // 学生实现：
    // 步骤1：处理边界情况（json_str为NULL或空字符串，返回1）
    // 步骤2：初始化栈（调用stackInit）
    // 步骤3：遍历json_str的每个字符：
    //        - 遇到左括号（{/[）：压栈（stackPush）
    //        - 遇到右括号（}/]）：弹栈并检查匹配（isBracketMatch），不匹配则返回0
    //        - 其他字符（如字母、数字、引号）：跳过
    // 步骤4：遍历结束后，若栈为空则返回1（合法），否则返回0（左括号多余）
    // 步骤5：销毁栈（stackDestroy）
    if(json_str==NULL || json_str[0]=='\0')
    {
        return 1;
    }
    Stack stack;
    if(stackInit(&stack,4,1000)==STACK_MEM_ERR)
    {
        return 0;
    }
    int len=(int)strlen(json_str);
    // 从左往右扫描。左括号存起来，右括号要与最近那个尚未配对的左括号比较。
    for(int i=0;i<len;i++)
    {
        if(isLeftBracket(json_str[i]))
        {
            // 基础版调用压栈后直接继续扫描，没检查是否因为容量或内存不足而失败。
            stackPush(&stack,json_str[i],i);
        }
        if(isRightBracket(json_str[i]))
        {
            StackElem peek;
            // 空栈（也就是一来就是右括号，在此之前无左括号）
            if (stackPop(&stack, &peek) != STACK_OK)
            {
                return 0; // 右括号没有对应左括号
            }
            // 括号类型不匹配
            if(!isBracketMatch(peek.bracket, json_str[i]))
            {
                return 0;
            }
        }
    }
    if (stackIsEmpty(&stack))
    {
        stackDestroy(&stack);
        return 1;
    }
    stackDestroy(&stack);
    return 0;
}

// 栈进阶版本实现
// 学生任务：学习状态管理，理解字符串内的括号不应该参与匹配，同时处理转义字符
int jsonBracketCheckAdvanced(const char *json_str)
{
    // 学生实现：
    // 步骤1：处理边界情况（json_str为NULL或空字符串，返回1）
    // 步骤2：初始化栈（调用stackInit）
    // 步骤3：初始化状态标记（in_string标记字符串状态，escape标记转义状态）
    // 步骤4：遍历json_str的每个字符：
    //        - 如果在字符串内（in_string为1）：
    //             * 如果在转义状态（escape为1）：取消转义状态，继续
    //             * 如果遇到转义字符'\\'：进入转义状态
    //             * 如果遇到引号'"'且不在转义状态：退出字符串状态
    //             * 字符串内的所有括号都不处理
    //        - 如果不在字符串内（in_string为0）：
    //             * 如果遇到引号'"'：进入字符串状态
    //             * 遇到左括号（{/[）：压栈（stackPush）
    //             * 遇到右括号（}/]）：弹栈并检查匹配（isBracketMatch），不匹配则返回0
    //             * 其他字符（如字母、数字、冒号等）：跳过
    // 步骤5：遍历结束后，检查栈是否为空且不在字符串内，两者都满足则返回1，否则返回0
    // 步骤6：销毁栈（stackDestroy）
    if (json_str == NULL || json_str[0] == '\0')
        return 1;

    // 初始化
    Stack stack;
    if (stackInit(&stack, 4, 1000) != STACK_OK)
        return 0;

    // in_string 记录是否在引号内，escape 记录当前字符是否被转义。
    int in_string = 0; ///< 是否在双引号内
    int escape = 0;    ///< 当前字符是否为转义字符
    int result = 1;
    int len = (int)strlen(json_str);

    for (int i = 0; i < len; i++)
    {
        char c = json_str[i];

        // 在字符串里只处理转义和退出双引号的时机，其他字符即使是括号也跳过。
        // 如果在双引号内
        if (in_string)
        {
            // 是否在转义
            if (escape)
            {
                escape = 0; // 转义掉的那个字符，忽略
            }
            else if (c == '\\')
            {
                escape = 1; // 进入转义状态
            }
            else if (c == '"')
            {
                in_string = 0; // 字符串结束
            }
            // 字符串内的括号都不参与匹配
        }
        // 如果不在双引号内
        else
        {
            // 是否进入字符串
            // 在字符串外读到双引号时进入字符串状态；如果没读到双引号，就按普通括号规则处理。
            if (c == '"')
            {
                in_string = 1;
            }
            // 没进，同基础版
            else if (isLeftBracket(c))
            {
                // 进阶版会检查压栈结果。出错只跳出循环，最后统一释放栈的内存。
                if (stackPush(&stack, c, i) != STACK_OK)
                {
                    result = 0;
                    break;
                }
            }
            else if (isRightBracket(c))
            {
                StackElem peek;
                if (stackPop(&stack, &peek) != STACK_OK)
                {
                    result = 0;
                    break;
                }
                if (!isBracketMatch(peek.bracket, c))
                {
                    result = 0;
                    break;
                }
            }
        }
    }

    // 栈空 and 不在字符串内，才符合要求
    // 就算没有多余括号，扫描结束时如果还在双引号里，也算检查失败。
    if (result && (!stackIsEmpty(&stack) || in_string))
        result = 0;

    stackDestroy(&stack);
    return result;
}

int main(){
    char str[100];
    // 输入JSON字符串
    scanf("%s", str); 
    // 栈基础版
    int result1 = jsonBracketCheckBasic(str);
    // 栈进阶版
    int result2 = jsonBracketCheckAdvanced(str);
    // 返回JSON括号匹配结果，基础版只能处理简单情况，进阶版总能返回正确答案
    printf("%d %d", result1,result2);
}