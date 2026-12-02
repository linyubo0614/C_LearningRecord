/**
 * @file
 * @brief 演示数组首元素地址、指针偏移及其解引用结果。
 */
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int i;
    int score[3] = {70,80,90};

    for(i =0; i<3; i++)
        printf("score[%d] = %d\n", i, score[i]);
    printf("\n");

    // score 在此表达式中转换为首元素指针，与显式的 &score[0] 指向相同位置。
    int *p1 = score;
    int *p2 = &score[0];
    // int 指针加 1 前进一个元素，p3 指向 score[1]。
    int *p3 = p1+1;

    printf("p1 = %p\n", p1);
    printf("p2 = %p\n", p2);
    printf("p3 = %p\n", p3);

    printf("\n");

    // 打印解引用结果可对照地址关系，前两个指针读取同一个元素。
    printf("*p1 = %d\n", *p1);
    printf("*p2 = %d\n", *p2);
    printf("*p3 = %d\n", *p3);

    return 0;

}
