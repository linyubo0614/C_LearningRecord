// 用三个指针观察数组地址。它们分别指向数组第一格、第一格、第二格。
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int i;
    int score[3] = {70,80,90};

    for(i =0; i<3; i++)
        printf("score[%d] = %d\n", i, score[i]);
    printf("\n");

    // 数组名 score 在这里能当作第一格地址使用，所以 p1 与 p2 相同。
    int *p1 = score;
    int *p2 = &score[0];
    // 指针加 1 跨过一个 int，指向数组第二项。
    int *p3 = p1+1;

    printf("p1 = %p\n", p1);
    printf("p2 = %p\n", p2);
    printf("p3 = %p\n", p3);

    printf("\n");

    // 在指针前加 *，可以读取它指向的元素。
    printf("*p1 = %d\n", *p1);
    printf("*p2 = %d\n", *p2);
    printf("*p3 = %d\n", *p3);

    return 0;

}
