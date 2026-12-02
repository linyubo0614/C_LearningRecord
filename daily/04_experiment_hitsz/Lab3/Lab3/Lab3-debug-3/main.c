/**
 * @file
 * @brief 对照二维数组的行指针写法和线性下标写法。
 */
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
/**
 * @param p 指向整行的指针，每行固定含 N 个 int。
 * @param m 要读取的行数。
 * @param n 每行要读取的列数，须小于或等于 N。
 */
void InputArray(int (*p)[N],int m, int n)
{
    int i,j;
    for(i=0;i<m;i++)
    {
        for(j=0;j<n;j++)
        {
            // p + i 跨过 i 个完整的行。取第 i 行后加 j 得到元素地址。
            scanf("%d",*(p+i)+j);
        }
    }
}

/**
 * @brief 按行输出矩阵，每个元素的最小字段宽度为 4。
 */
void OutputArray(int (*p)[N],int m, int n)
{
    int i,j;
    for(i=0;i<m;i++)
    {
        for(j=0;j<n;j++)
        {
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
    // 调试观察：*arr 在实参位置转换为 int *，当前启用的函数期望 int (*)[N]。
    // 可对照上方以 arr 为实参的写法以及已注释的线性访问版本。
    InputArray(*arr, M, N);   // 输入数组元素
    OutputArray(*arr, M, N);  // 输出数组元素

    return 0;
}
