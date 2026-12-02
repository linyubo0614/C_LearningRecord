/**
 * @file
 * @brief 对一行中的英文字母执行循环右移一位，并保留大小写。
 */
#include <stdio.h>

int main()
{
    char arr[100];
    fgets(arr, 100, stdin);

    // 扫描到换行或字符串终止符即停，原有换行字符保留在缓冲区。
    for (int i = 0; arr[i] != '\0' && arr[i] != '\n'; i++)
    {
        // 小写和大写各自循环，非字母保持原样。
        if (arr[i] >= 'a' && arr[i] <= 'z')
        {
            if (arr[i] == 'z')
            {
                arr[i] = 'a';
            }
            else
            {
                arr[i] = arr[i] + 1;
            }
        }
        else if (arr[i] >= 'A' && arr[i] <= 'Z')
        {
            if (arr[i] == 'Z')
            {
                arr[i] = 'A';
            }
            else
            {
                arr[i] = arr[i] + 1;
            }
        }
    }

    // 输出会追加一个换行。若 fgets 已保留输入换行，末尾会出现两个换行。
    printf("%s\n", arr);
    return 0;
}