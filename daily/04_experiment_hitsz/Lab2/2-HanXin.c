/**
 * @file
 * @brief 从正整数 1 开始枚举满足三个同余条件的最小解。
 */
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int x=1,find=0;
    printf("before while\n");
    while(!find)
    {
        // 三个余数条件须同时满足，首次命中即为最小正整数解。
        if(x%3==2 && x%5==3 && x%7==2)
        {
            printf("x = %d\n",x);
            find = 1;
            
        }
        // 本轮依然执行自增和跟踪输出，循环在下一次判定时退出。
        x++;
       

        printf("in while:x=%d\n",x);
    }
    return 0;
}
