// 程序逐个读入五个姓名，按字符串的字节顺序挑出最小的一个。
#include <stdio.h>
//#include <string.h>
#define ARRA_SIZE 80

#include <stdio.h>
#include <string.h>
#define ARRA_SIZE 80

int strcmp(const char* str1, const char* str2)
{
	// 两个指针并排向前走，只要当前位置字符相同且没到结尾，就继续比较下一对。
	while ((*str1) && (*str1 == *str2))
	{
		str1++;
		str2++;
	}


	// 停下后按无符号字节比较当前位置的两个字符。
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
    // 第一条姓名先复制给 min 做起点。gets 本身不限制长度，输入必须能装进数组并留出结尾位置。
    gets(str);
    strcpy(min,str);
    for(n = 1; n < 5; n++)
    {
        gets(str);
        // 新的姓名更小时才复制到 min。循环结束后，min 保存五个姓名中最小的一个。
        if(strcmp(str,min) < 0)
        {
            strcpy(min, str);
        }
    }
    printf("The min is:");
    puts(min);
}

