/**
 * @file
 * @brief 使用动态栈检查花括号与方括号的嵌套关系。
 * @details 进阶版同时跟踪双引号和转义状态。两版的校验范围均限于括号及相关状态。
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 栈元素：存储括号类型（{/}/[/]）和所在索引（便于报错定位）
typedef struct {
    char bracket;  // 括号字符
    int position;  // 括号在JSON字符串中的位置（从0开始）
} StackElem;

// 栈结构体（动态扩容，避免固定容量限制）
typedef struct {
    // data 由栈持有。非空时，有效元素位于下标 0 至 top。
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
/**
 * @pre stack 指向可写的栈对象，其旧缓冲区已由调用方处理。
 * @return 容量参数非法或初次分配失败时返回 STACK_MEM_ERR。
 */
StackResult stackInit(Stack* stack, int init_capacity, int max_capacity){
    // 学生实现：
    // 步骤1：检查init_capacity和max_capacity合法性（init <= max，且均>0）
    // 步骤2：为stack->data分配内存（malloc）
    // 步骤3：初始化top=-1，capacity=init_capacity，max_capacity=max_capacity
    // 步骤4：返回对应结果（STACK_OK/STACK_MEM_ERR）
    if((init_capacity > max_capacity) || init_capacity <=0 || max_capacity <=0)
    {
        return STACK_MEM_ERR;
    }

    stack->data=(StackElem*)malloc(init_capacity*sizeof(StackElem));
    if (stack->data == NULL)
    {
        return STACK_MEM_ERR;
    }

    stack->top=-1;
    stack->capacity=init_capacity;
    stack->max_capacity=max_capacity;

    return STACK_OK;
}

// 2. 压栈（将数据存入栈）
/**
 * @param stack 已成功初始化的栈。
 * @param bracket 待保存的括号字符。
 * @param position 字符在输入中的字节下标。
 */
StackResult stackPush(Stack *stack, char bracket, int position)
{
    // 学生实现：
    // 步骤1：检查栈是否满（top+1 == capacity），若满则尝试扩容（需不超过max_capacity）
    // 步骤2：扩容失败返回STACK_FULL，成功则更新capacity
    // 步骤3：栈顶指针+1，存入bracket和position
    // 步骤4：返回STACK_OK
    if ((stack->top + 1) >= stack->capacity)
    {
        // 已达最大容量,无法扩容
        if (stack->capacity >= stack->max_capacity)
        {
            return STACK_FULL;
        }
        // 还没满，尝试扩容
        int new_capacity=stack->capacity+1;
        if (new_capacity > stack->max_capacity) 
        {
            new_capacity = stack->max_capacity;
        }
        // 通过临时指针接收 realloc 结果，失败时保留原缓冲区和栈内容。
        StackElem *result = (StackElem *)realloc(stack->data,new_capacity * sizeof(StackElem));
        if(result==NULL)
        {
            return STACK_MEM_ERR;
        }

        stack->data = result; // 接回新指针
        stack->capacity = new_capacity; // 更新容量
    }

    stack->top++;
    stack->data[stack->top].bracket = bracket;
    stack->data[stack->top].position = position;

    return STACK_OK;
}
// 3. 弹栈（取出栈顶元素，通过elem输出）
/**
 * @param[out] elem 成功时接收旧栈顶，空栈时保持原值。
 */
StackResult stackPop(Stack* stack, StackElem* elem)
{
    // 学生实现：
    // 步骤1：检查栈是否空（stackIsEmpty），空则返回STACK_EMPTY
    // 步骤2：将栈顶元素赋值给elem（bracket和position）
    // 步骤3：栈顶指针-1
    // 步骤4：返回STACK_OK
    if(stackIsEmpty(stack))
    {
        return STACK_EMPTY;
    }
    *elem=stack->data[stack->top];
    stack->top--;
    return STACK_OK;
}
// 4. 查看栈顶
/**
 * @param[out] elem 成功时接收栈顶副本，调用不会改变栈深度。
 */
StackResult stackPeek(Stack* stack, StackElem* elem) {
    // 学生实现：
    // 步骤1：检查栈是否空（stackIsEmpty），空则返回STACK_EMPTY
    // 步骤2：将栈顶元素赋值给elem（bracket和position）
    // 步骤3：返回STACK_OK
    if(stackIsEmpty(stack))
    {
        return STACK_EMPTY;
    }
    *elem=stack->data[stack->top];
    return STACK_OK;

}

// 5. 判空（返回1表示空，0表示非空）
int stackIsEmpty(const Stack* stack){
    // 学生实现：返回stack->top == -1 ? 1 : 0
    return stack->top==-1?1:0;
}

// 6. 销毁栈（释放内存）
/**
 * @pre stack 已成功初始化，每次初始化对应一次销毁。
 * @note 销毁后需要重新初始化才能继续使用。
 */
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
/**
 * @return 扫描到末尾且栈为空时返回 1，空输入也返回 1。
 * @note 基础版直接检查所有括号字符，包括引号内的括号。
 */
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
    for(int i=0;i<len;i++)
    {
        if(isLeftBracket(json_str[i]))
        {
            // 当前基础版未检查压栈返回值，容量或分配失败时继续扫描。
            stackPush(&stack,json_str[i],i);
        }
        if(isRightBracket(json_str[i]))
        {
            StackElem peek;
            // 两个早退分支直接返回；栈释放位于扫描完成后的路径。
            if (stackPop(&stack, &peek) != STACK_OK)
            {
                return 0; // 右括号没有对应左括号
            }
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
/**
 * @return 括号配对且扫描结束时已离开字符串则返回 1，失败返回 0。
 */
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

    int in_string = 0; // 是否在 "..." 内
    int escape = 0;    // 当前字符是否为转义字符
    int result = 1;
    int len = (int)strlen(json_str);

    // escape 仅在字符串内部使用，为真时跳过当前字符的语法含义。
    for (int i = 0; i < len; i++)
    {
        char c = json_str[i];
        // 进入字符串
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
        else
        {
            // 是否进入字符串
            if (c == '"')
            {
                in_string = 1;
            }
            // 没进，同基础版
            else if (isLeftBracket(c))
            {
                // 通过记录失败状态并跳出循环，继续走函数末尾的统一释放路径。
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
    if (result && (!stackIsEmpty(&stack) || in_string))
        result = 0;

    stackDestroy(&stack);
    return result;
}

int main(){
    char str[100];
    // 输入JSON字符串
    // 两次检查共用同一输入。%s 读取到空白即停止，调用方须限制输入长度。
    scanf("%s", str); 
    // 栈基础版
    int result1 = jsonBracketCheckBasic(str);
    // 栈进阶版
    int result2 = jsonBracketCheckAdvanced(str);
    // 返回JSON括号匹配结果，基础版只能处理简单情况，进阶版总能返回正确答案
    printf("%d %d", result1,result2);
}