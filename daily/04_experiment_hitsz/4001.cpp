// 用字符串读入两个大整数，像纸上列竖式一样从个位开始相加。
#include <stdio.h>
#include <string.h>

int main()
{
    // num1 和 num2 保存原始字符，a 和 b 保存转换后的数字，ans 保存结果。输入每个数最多 54 位。
    char num1[55] = {0};
    char num2[55] = {0};
    int a[55] = {0};
    int b[55] = {0};
    int ans[60] = {0};

    scanf("%s %s", num1, num2);

    // 获取位数
    int len1 = strlen(num1);
    int len2 = strlen(num2);

    // 倒着读取数字串，方便计算，让个位放在下标 0；字符减去 '0' 得到数字。（ASCII的规则，数字从‘0’开始）
    for (int i = 0; i < len1; i++)
    {
        a[i] = num1[len1 - 1 - i] - '0';
    }
    for (int i = 0; i < len2; i++)
    {
        b[i] = num2[len2 - 1 - i] - '0';
    }

    // 只算到最长数字的最高位。较短的数组已初始化为 0，所以缺少的高位会当作 0。
    int maxLen = (len1 > len2) ? len1 : len2;

    int carry = 0;

    // 两位数字与进位相加，除以10，余数存本位，商留给下一位。
    for (int i = 0; i < maxLen; i++)
    {
        int sum = a[i] + b[i] + carry;
        ans[i] = sum % 10;
        // 新的进位
        carry = sum / 10;
    }

    // 如果处理到最高位后还有进位，就把它单独放到更高一位。
    if (carry > 0)
    {
        ans[maxLen] = carry;
        maxLen++;
    }

    // 答案数组的个位在最前，所以打印时从最后一个有效位置往回走。
    for (int i = maxLen - 1; i >= 0; i--)
    {
        printf("%d", ans[i]);
    }
    printf("\n");

    return 0;
}