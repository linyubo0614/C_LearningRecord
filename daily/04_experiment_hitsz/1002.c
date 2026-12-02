/**
 * @file
 * @brief 以 1990-01-01 为起点计算日期在五天周期中的位置。
 */
// 任务要求:
// 三天打渔，两天晒网
// 推测某日是在打渔还是筛网

#include <stdio.h>

// 判断是否是闰年
int is_leap_year(int year)
{
    // 需要能被4整除且不被100整除 或者 能被400整除
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

int main()
{
    int year, month, day;
    // 输入约定为 YYYY-MM-DD，格式串中的连字符匹配字面字符。
    scanf("%d-%d-%d", &year, &month, &day);

    // 检查输入的合法性
    if (year < 1990 || month < 1 || month > 12 || day < 1 ||(month == 2 && day > (is_leap_year(year) ? 29 : 28)) || (month == 4 || month == 6 || month == 9 || month == 11) && day > 30 || day > 31)
    {
        printf("Invalid input\n");
        return 0;
    }
    // ------------先计算输入年1.1到1990年1.1的天数---------------------//
    int days = 0;

    // 计算从1990年到输入年1.1日的累计天数
    for (int y = 1990; y < year; y++)
    {
        days += is_leap_year(y) ? 366 : 365;
    }

    // ---------接下来计算输入年1.1到输入日，由月份累计的天数-----------//
    // 每个月的天数
    // 数组按自然月顺序排列，月份 m 对应下标 m - 1。
    int month_days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    // 如果是闰年，2月有29天
    if (is_leap_year(year))
    {
        month_days[1] = 29;
    }

    // 计算月份的天数
    for (int m = 1; m < month; m++)
    {
        days += month_days[m - 1];
    }

    // -------------------------加上当前月份的天数------------------- //
    days += day-1; // 减去1，因为1990年1月1日是第0天


    // ----------------------------- 判断 -----------------------------//
    // 判断是打渔还是晒网
    // 周期从零计数，余数 0 至 2 为工作日，余数 3 至 4 为休息日。
    if (days % 5 < 3)
    {
        printf("working\n");
    }
    else
    {
        printf("rest\n");
    }

    return 0;
}