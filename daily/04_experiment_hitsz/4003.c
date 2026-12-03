// 把英文字母移到下一位，保持大小写，到字母表末尾时回到开头。
#include <stdio.h>

int main()
{
    char arr[100];
    // fgets 把输入放到字符数组里，读到换行且有空间时也会保留换行。
    fgets(arr, 100, stdin);

    // 循环逐个检查字符，看到换行或字符串结束符就停止。
    for (int i = 0; arr[i] != '\0' && arr[i] != '\n'; i++)
    {
        // 如果是小写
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
        // 大写字母用同样的方法单独处理。空格、数字和标点保持原样。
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

    // 这里打印原缓冲区并再加一个换行。若输入的换行被保留下来，末尾会有两个换行。
    printf("%s\n", arr);
    return 0;
}