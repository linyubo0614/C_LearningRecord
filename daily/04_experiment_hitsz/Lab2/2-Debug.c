/**
 * @file
 * @brief 通过级数求值练习函数调用和数值调试。
 */
#include <stdio.h>
#include <stdlib.h>

int fact(int n);
int multi(int n);

int main()
{
    int i;
    // sum 以常数项 1 起步，eps 是判断是否继续求下一项的阈值。
    double sum=1,item=1,eps=1e-6;
    for(i=1;item>=eps;i++)
    {
        // 调试观察：两个函数返回 int，因此此处先做整除，再把结果转换为 double。
        item=fact(i)/multi(2*i+1);
        sum=sum+item;
    }
    printf("PI=%.5f\n",sum*2);
    return 0;
}

/**
 * @brief 按累乘构造 n 的阶乘。
 * @note 当前 res 在第一次参与乘法之前没有初始化，可在调试器中观察。
 */
int fact(int n)
{
    int i;
    int res;
    for(i=1;i<=n;i++)
        res=res*i;
    return res;
}

/**
 * @brief 累乘从 3 到 n 的奇数，初始乘积为 1。
 */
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


