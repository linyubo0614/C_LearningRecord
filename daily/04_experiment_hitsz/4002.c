// 从一行文字中取出英文单词，忽略大小写，统计不同单词的数量。
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

bool is_word_exist(char words[][50], int count, const char *target)
// words 保存已经遇到的单词。这里只查前 count 项，因为后面的数组位置还没填。
{
    for (int i = 0; i < count; i++)
    {
        // strcmp 返回 0 表示两个字符串完全相同，此时可以立刻告诉调用方已经见过。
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

    // fgets 读取一行到 text。每个英文单词最多应有 49 个字母，最后一格需要存字符串结束符。
    fgets(text, 1000, stdin);

    char *p = text;
    char temp[50];

    // p 指向还没处理的输入。每一轮先找下一个单词的开头，再读完整的单词。
    while (*p != '\0')
    {
        // 如果既不是末尾也不是a-z，A-Z之间的字符（不是正常句子该有的成分），跳过
        while (*p != '\0' && !((*p >= 'a' && *p <= 'z') || (*p >= 'A' && *p <= 'Z')))
        {
            p++;
        }
        if (*p == '\0')
            break;

        // q 指向临时数组下一个要写的位置。p 每读一个字母，q 就写入它的小写形式。
        char *q = temp;
        while ((*p >= 'a' && *p <= 'z') || (*p >= 'A' && *p <= 'Z'))
        {
            // 转为小写，同时记录入temp
            *q = tolower(*p);
            p++;
            q++;
        }
        // 写入字符串结束符后，临时数组才可以交给 strcmp 和 strcpy。
        *q = '\0';

        // 单词还没存过时才加入列表，并增加计数。
        if (!is_word_exist(words, count, temp))
        {
            // 存入列表
            strcpy(words[count], temp);
            // 计数加一
            count++;
        }
    }

    printf("%d\n", count);
    return 0;
}