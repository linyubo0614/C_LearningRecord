/**
 * @file
 * @brief 使用逆序十进制位数组完成长整数加法。
 */
#include <stdio.h>
#include <string.h>

int main()
{
    char num1[55] = {0};
    char num2[55] = {0};
    int a[55] = {0};
    int b[55] = {0};
    int ans[60] = {0};

    // 输入约定为两个十进制数字串，每个至多 54 位，末尾留出字符串终止符。
    scanf("%s %s", num1, num2);

    int len1 = strlen(num1);
    int len2 = strlen(num2);

    // 逆序后，下标 0 对应个位。数组预先清零，较短操作数的高位自然补零。
    for (int i = 0; i < len1; i++)
    {
        a[i] = num1[len1 - 1 - i] - '0';
    }
    for (int i = 0; i < len2; i++)
    {
        b[i] = num2[len2 - 1 - i] - '0';
    }

    int maxLen = (len1 > len2) ? len1 : len2;

    int jinwei = 0;

    // jinwei 保存上一低位产生的进位，每轮仅处理当前十进制位。
    for (int i = 0; i < maxLen; i++)
    {
        int sum = a[i] + b[i] + jinwei;
        ans[i] = sum % 10;
        // 新的进位
        jinwei = sum / 10;
    }

    // 最高有效位相加后仍有进位时，结果比最长输入多一位。
    if (jinwei > 0)
    {
        ans[maxLen] = jinwei;
        maxLen++;
    }

    // 结果按高位到低位输出，恢复人读的十进制顺序。
    for (int i = maxLen - 1; i >= 0; i--)
    {
        printf("%d", ans[i]);
    }
    printf("\n");

    return 0;
}