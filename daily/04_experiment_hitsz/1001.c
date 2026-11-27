// 模拟计算
// 输入一个式子计算结果，不需要按照正常的计算顺序
#include <stdio.h>
int main()
{
    int a, b;
    char shizi;
    int result = 0;
    int first = 1; // 标记是否是第一个运算数

    while (1)
    {
        // 之所以可以这样干是因为本作业考虑的算式不带括号
        // 因此第一个一定是数字，作为初始数值
        if (first)
        {
            // 获取第一个数字
            scanf("%d", &a);
            result = a;
            first = 0;
        }
        else
        {
            // 显然必须是数字与运算符交替出现
            // 作业要求无需先乘除后加减，提供了很大便利
            scanf(" %c",&shizi);
            if (shizi != '+' && shizi != '-' && shizi != '*' && shizi != '/' && shizi != '=')
            {
                printf("错误的运算符:%c\n", shizi);
                return 0;
            }
            // 先匹配是不是等号
            // 遇到等号，结束输入
            if (shizi == '=')
            {
                break; 
            }

            scanf("%d", &b);

            // 按从左到右的顺序计算
            switch (shizi)
            {
            case '+':
                result += b;
                break;
            case '-':
                result -= b;
                break;
            case '*':
                result *= b;
                break;
            case '/':
                if (b == 0)
                {
                    printf("除数不能为零\n");
                    return 0;
                }
                result /= b;
                break;
            }
        }
    }

    printf("%d\n", result);
    return 0;
}
