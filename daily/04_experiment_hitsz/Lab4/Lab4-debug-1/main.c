/**
 * @file
 * @brief 比较五个姓名并输出按字节顺序最小的一个。
 */
#include <stdio.h>
//#include <string.h>
#define ARRA_SIZE 80

#include <stdio.h>
#include <string.h>
#define ARRA_SIZE 80

/**
 * @brief 使用无符号字节顺序比较以空字符结尾的字符串。
 * @return 按小于、相等、大于分别返回 -1、0、1。
 */
int strcmp(const char* str1, const char* str2)
{
	// 跳过共同前缀，遇到首个差异或首串结束时停止。
	while ((*str1) && (*str1 == *str2))
	{
		str1++;
		str2++;
	}


	// 按无符号字节比较当前位置，字符类型的默认符号性不影响顺序。
	if (*(unsigned char*)str1 > *(unsigned char*)str2)
	{
		return 1;
	}
	else if (*(unsigned char*)str1 < *(unsigned char*)str2)
	{
		return -1;
	}
	else
	{
		return 0;
	}
}

int main()
{
    int n ;
    char str[ARRA_SIZE], min[ARRA_SIZE];

    printf("Please enter 5 names:\n");
    // 第一条输入作为比较基准。gets 无长度参数，示例依赖输入适合目标数组。
    gets(str);
    strcpy(min,str);
    for(n = 1; n < 5; n++)
    {
        gets(str);
        // 严格小于才替换当前最小值，相同姓名保留最早读入的候选。
        if(strcmp(str,min) < 0)
        {
            strcpy(min, str);
        }
    }
    printf("The min is:");
    puts(min);
}

