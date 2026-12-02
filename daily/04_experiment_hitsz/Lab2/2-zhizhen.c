/**
 * @file
 * @brief 演示数组形参接收首元素地址后对实参数组的修改。
 */
#include <stdio.h>
#include <stdlib.h>
/**
 * @param a 调用方数组的首元素地址，至少有 3 个可写元素。
 * @param num 传入的元素数量，当前实现直接操作固定下标 2。
 */
void fun(int a[], int num)
{
    a[2] = 4;
}

int main()
{
    int a[3] = {1,2,3};
    // fun 通过共享地址写回第三个元素，随后输出修改后的数组。
    fun(a,3);
    for(int i =0; i<3;i++){
        printf("%d ", a[i]);
    }
    return 0;
}
