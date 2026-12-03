// 用级数近似圆周率，并观察函数里的计算问题。
#include <stdio.h>
#include <stdlib.h>

int fact(int n);
int multi(int n);

int main()
{
    int i;
    // 先把常数项 1 放到 sum 里，item 保存上一项，eps 是判断是否继续的阈值。
    double sum=1,item=1,eps=1e-6;
    for(i=1;item>=eps;i++)
    {
        // 两个返回值都是整数，除法先舍掉小数，再把结果存为 double。
        item=fact(i)/multi(2*i+1);
        sum=sum+item;
    }
    printf("PI=%.5f\n",sum*2);
    return 0;
}

// 这里打算从 1 乘到 n。调试时观察 res：它在第一次参与乘法前没有被赋值，所以无法保证得出阶乘。
int fact(int n)
{
    int i;
    int res;
    for(i=1;i<=n;i++)
        res=res*i;
    return res;
}

// 另一个函数从 3 开始每次增加 2，把遇到的奇数乘起来。res 从 1 开始，对乘积没有影响。
int multi(int n)
{
    int i;
    int res=1;
    for(i=3;i<=n;i=i+2)
    {
         res=res*i;
    }
    return res;
}


