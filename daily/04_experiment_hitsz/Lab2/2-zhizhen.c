// 观察把数组交给函数后，函数里的修改怎样反映到原数组。
#include <stdio.h>
#include <stdlib.h>
// 这里 a 接收调用方数组首元素的地址，num 虽然传进来了，这段函数没有使用它。
void fun(int a[], int num)
{
    // 数组从 0 开始编号，此处直接修改原数组的第三项。
    a[2] = 4;
}

int main()
{
    int a[3] = {1,2,3};
    fun(a,3);
    // 打印 main 中的数组，检查函数对第三项的修改。
    for(int i =0; i<3;i++){
        printf("%d ", a[i]);
    }
    return 0;
}
