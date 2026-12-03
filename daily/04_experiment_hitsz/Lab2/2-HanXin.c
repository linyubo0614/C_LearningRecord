// 从 1 开始猜人数，找出除以 3 余 2、除以 5 余 3、除以 7 余 2 的第一个数。
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int x=1,find=0;
    printf("before while\n");
    while(!find)
    {
        // % 取余数，&& 要求三个比较同时成立。每次只检查 x 这一个候选。
        if(x%3==2 && x%5==3 && x%7==2)
        {
            printf("x = %d\n",x);
            find = 1;
            
        }
        // 即使本轮找到了答案，下面的加 1 和调试输出仍会执行，到下一轮检查时才停止。
        x++;
       

        printf("in while:x=%d\n",x);
    }
    return 0;
}
