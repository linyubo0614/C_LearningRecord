// 这个例子把二维数组按行读入和打印，展示几种传递同一块数组的方法。
//输入一个3行4列的二维数组，然后输出这个二维数组的元素值
#include <stdio.h>
#define M 3
#define N 4

/*
//方法1
void InputArray(int p[][N],int m, int n)
{
    int i,j;
    for(i=0;i<m;i++)
    {
        for(j=0;j<n;j++)
        {
            scanf("%d",&p[i][j]);
        }
    }
}

void OutputArray(int p[][N],int m, int n)
{
    int i,j;
    for(i=0;i<m;i++)
    {
        for(j=0;j<n;j++)
        {
            printf("%4d",p[i][j]);
        }
        printf("\n");
    }
}
*/


//方法2
// 这里的 p 指向一整行，每行固定有 N 个整数。因此 p 加 1 会跳到下一行。
void InputArray(int (*p)[N],int m, int n)
{
    int i,j;
    // 外层选择第 i 行，内层从该行第一列走到第 n 列。每一行的列下标重新从 0 开始。
    for(i=0;i<m;i++)
    {
        for(j=0;j<n;j++)
        {
            // 先用 p+i 找到第 i 行，取出这一行，再加 j 得到第 j 列的地址，交给 scanf 写值。
            scanf("%d",*(p+i)+j);
        }
    }
}

void OutputArray(int (*p)[N],int m, int n)
{
    int i,j;
    for(i=0;i<m;i++)
    {
        for(j=0;j<n;j++)
        {
            // 在元素地址前再加一个 *，就得到可以打印的整数。%4d 给每个数字至少留 4 个字符宽。
            printf("%4d",*(*(p+i)+j));
        }
        printf("\n");
    }
}



/*
//方法3
void InputArray(int *p, int m, int n)
{
    int i, j;
    for (i = 0; i < m; i++)
    {
        for (j = 0; j < n; j++)
        {
            scanf("%d", p + i * n + j);  // 等价于 &p[i * n + j]
        }
    }
}

void OutputArray(int *p, int m, int n)
{
    int i, j;
    for (i = 0; i < m; i++)
    {
        for (j = 0; j < n; j++)
        {
            printf("%4d", *(p + i * n + j));  // 等价于 p[i * n + j]
        }
        printf("\n");
    }
}
*/

int main()
{
    int arr[M][N];    // 定义3行4列的二维数组
    //方法1和方法2
    //InputArray(arr, M, N);   // 输入数组元素
    //OutputArray(arr, M, N);  // 输出数组元素

    //方法3
    // 这里传的是首个整数的地址，当前函数却要求一整行的地址。
    InputArray(*arr, M, N);   // 输入数组元素
    OutputArray(*arr, M, N);  // 输出数组元素

    return 0;
}
