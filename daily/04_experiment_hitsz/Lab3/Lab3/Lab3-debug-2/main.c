// 对比调用 swap 前后的两次输出，观察函数为什么没有改变外部的两个整数。
#include <stdio.h>

void swap(int x, int y){
    // t 暂存旧的 x，避免 x 被 y 覆盖后找不到原来的 x。
    int t = x;
    x = y;
    y = t;
}

int main()
{
    int a = 11, b = 99;
    printf("Before swap: a = %d, b = %d\n", a, b);

    // 调用将两个数值复制到形参，交换副本不会改动 main 中的变量。
    swap(a, b);
    printf("After swap: a = %d, b = %d\n", a, b);
    return 0;
}
