// 查找真因数之和互相等于对方的两个整数。
#include <stdio.h>
#include <math.h>

// 计算并返回一个数的真因数之和（不含自身）
int sum_of_divisors(int num)
{
    if (num <= 1)
        return 0;
    int sum = 1; // 1是任何大于1的正整数的真因数

    // 一对分解组合必定有其中一个数字小于该数字的根号（反证法可知）
    int limit = (int)sqrt(num);

    // 只查到平方根（数学）；找到小因数时，用原数除以它得到配对的大因数。
    for (int i = 2; i <= limit; i++)
    {
        if (num % i == 0)
        {
            // 加上较小的因子
            sum += i;

            // 两个因子相同的话不重复计入
            // 两个因数相等时只加一次。
            if (i != (num / i))
            {
                // 加上配对的另一个因数
                sum += (num / i);
            }
        }
    }
    return sum;
}

int main()
{
    int n;
    scanf("%d", &n);
    for (int a = 2; a <= n; a++)
    {
        // 每个 a 只有一个可能的伙伴 b，先算出它，再检查范围和反向关系。
        int b = sum_of_divisors(a);

        // 条件：b在范围内，且b大于a（确保小的在前且不重复输出）
        // 要求 b 大于 a，这样数对只会按从小到大的顺序打印一次。
        if (b > a && b < n)
        {
            if (sum_of_divisors(b) == a)
            {
                printf("(%d,%d)\n", a, b);
            }
        }
    }
    return 0;
}