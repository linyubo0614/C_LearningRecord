// 按输入顺序计算整数算式，读到等号后输出结果。
// 模拟计算
// 输入一个式子计算结果，不需要按照正常的计算顺序
#include <stdio.h>
int main()
{
    // a 存第一个数，b 存后来读到的数，shizi（式子）存运算符（此次命名不规范，后来都改了）。result 随计算不断更新。
    int a, b;
    char shizi;
    int result = 0;
    int first = 1; // 标记是否是第一个运算数

    while (1)
    {
        // 之所以可以这样干是因为本作业考虑的算式不带括号
        // 因此第一个一定是数字，作为初始数值
        // 第一次只读一个整数，用它初始化结果。从第二次循环开始，每次先找运算符。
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
            // %c 前面的空格会先跳过输入里的空格或回车，再读运算符本身。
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

            // 读到等号时上面已经退出循环。能走到这里，说明后面应该还有一个整数。
            scanf("%d", &b);

            // 按从左到右的顺序计算
            // switch 根据运算符挑选一种计算。各 case 末尾的 break 退出 switch，外层循环继续读。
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
                // 先检查除数是否为 0；整数除法会舍去小数部分。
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
