/**
 * @file
 * @brief 统计一行文本中忽略大小写的不同英文单词数量。
 */
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

/**
 * @brief 在线性词表中查找已归一化的单词。
 * @param words 已保存的单词，单行容量 50 字节，含终止符。
 * @param count 前 count 行有效。
 * @param target 以空字符结尾的目标词。
 * @return 找到完全相同的单词时返回 true。
 */
bool is_word_exist(char words[][50], int count, const char *target)
{
    for (int i = 0; i < count; i++)
    {
        if (strcmp(words[i], target) == 0)
        {
            return true;
        }
    }
    return false;
}

int main()
{
    char text[1000];
    char words[1000][50];
    int count = 0;

    // 输入约定单个单词最多 49 个英文字母，以便在临时缓冲区末尾写入终止符。
    fgets(text, 1000, stdin);

    char *p = text;
    char temp[50];

    while (*p != '\0')
    {
        // 连续的英文字母定义一个词，其他字符都作为分隔符跳过。
        while (*p != '\0' && !((*p >= 'a' && *p <= 'z') || (*p >= 'A' && *p <= 'Z')))
        {
            p++;
        }
        if (*p == '\0')
            break;

        // p 扫描原始输入，q 构造小写单词。两条指针各自向前推进。
        char *q = temp;
        while ((*p >= 'a' && *p <= 'z') || (*p >= 'A' && *p <= 'Z'))
        {
            *q = tolower(*p);
            p++;
            q++;
        }
        *q = '\0';

        // 仅在候选不存在时追加，count 同时表示有效词数和下一个空槽。
        if (!is_word_exist(words, count, temp))
        {
            strcpy(words[count], temp);
            count++;
        }
    }

    printf("%d\n", count);
    return 0;
}