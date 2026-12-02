/**
 * @file
 * @brief 使用首尾指针原地反转字符串。
 */
#include <stdio.h>
#include <string.h>
#define MAX_SIZE 100
int main() {
    char str[MAX_SIZE];
    char *p, *q, temp;
    puts("Please enter a string:");
    // 示例依赖输入为非空字符串且能放入 str，末尾须留出终止符空间。
    gets(str);
    p = str;
    // 尾指针定位到最后一个有效字符，终止符保留在原位。
    q = str + strlen(str) - 1;
    // 每次交换后向中间各移动一位，相遇或交错时完成反转。
    while (p < q) {
        temp = *p;
        *p = *q;
        *q = temp;
        p++;
        q--;
    }
    puts(str);
    return 0;
}
