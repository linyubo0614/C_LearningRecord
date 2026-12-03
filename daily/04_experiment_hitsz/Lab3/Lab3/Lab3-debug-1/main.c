// 用一个整数和一个指针，分别观察数值、整数的地址和指针变量自己的地址。
#include <stdio.h>
int main()
{
    int a = 10;

    // p 初始为空。&a 取出 a 的地址，赋值以后，p 就能通过这个地址找到 a。
    int *p = NULL;
    p = &a;

    // %p 显示地址，*p 读取指针指向的值，&p 取指针自己的地址。
    printf("a is %d, &a is %p\n\n", a, &a);
    printf("p is %p, *p is %d, &p is %p\n",p, *p, &p);

    return 0;
}
