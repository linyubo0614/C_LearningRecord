/**
 * @file
 * @brief 对照函数调用前后的输出，观察整数形参的按值传递。
 */
#include <stdio.h>

/**
 * @brief 交换本次调用中的形参副本。
 */
void swap(int x, int y){
    int t = x;
    x = y;
    y = t;
}

int main()
{
    int a = 11, b = 99;
    printf("Before swap: a = %d, b = %d\n", a, b);

    // 调用只传入 a、b 的值，所以返回后两个局部变量保留调用前的值。
    swap(a, b);
    printf("After swap: a = %d, b = %d\n", a, b);
    return 0;
}
