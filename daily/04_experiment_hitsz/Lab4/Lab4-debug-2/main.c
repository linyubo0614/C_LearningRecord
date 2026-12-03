// 从两端向中间交换字符，在原数组中反转字符串。
#include <stdio.h>
#include <string.h>
#define MAX_SIZE 100
int main() {
    char str[MAX_SIZE];
    char *p, *q, temp;
    puts("Please enter a string:");
    // gets 把一整行存入 str。这段写法需要输入非空，而且长度要小于数组容量。
    gets(str);
    // p 指向第一字符，q 用字符串长度找到最后一个字符。字符串结束符在 q 后面，不会被交换。
    p = str;
    q = str + strlen(str) - 1;
    while (p < q) {
        // 先用 temp 保存左边字符，再把右边移到左边，最后把 temp 放到右边。
        temp = *p;
        *p = *q;
        *q = temp;
        // 每换完一对，两根指针各向中间走一步。遇到同一格或互相跨过后就完成了。
        p++;
        q--;
    }
    puts(str);
    return 0;
}
