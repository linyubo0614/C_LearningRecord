/**
 * @file
 * @brief 对照整数的地址、指针保存的地址与指针变量自己的地址。
 */
#include <stdio.h>
int main()
{
    int a = 10;

    int *p = NULL;
    // 建立 p 到 a 的指向关系后，*p 才可读取 a 的值。
    p = &a;

    // p 与 &a 指向同一对象，&p 则是保存该地址的指针变量的位置。
    printf("a is %d, &a is %p\n\n", a, &a);
    printf("p is %p, *p is %d, &p is %p\n",p, *p, &p);

    return 0;
}
