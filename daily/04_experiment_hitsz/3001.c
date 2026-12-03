// 先把输入分成偶数和奇数两组，再交替取出；如果取出的值与刚刚打印的值相同，就跳过这次打印。
#include <stdio.h>
/**
 * 本任务
*/

int main(void) {
    int n;
    scanf("%d", &n);

    if (n == 0) {
        printf("\n");
        return 0;
    }

    int arr[n];
    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    // 两组各留 n 个位置，因为输入有可能全是偶数或全是奇数。
    int ou[n], ji[n];
    int oucount = 0, jicount = 0;

    // 1. 按原顺序分裂为两个数组
    for (int i = 0; i < n; i++) {
        // 先按当前计数找到空位，把值放进去，计数再增加 1。
        if (arr[i] % 2 == 0) {
            ou[oucount++] = arr[i];
        } 
        else {
            ji[jicount++] = arr[i];
        }
    }

    // 2. 交替合并，并且去除重复项
    int i = 0, j = 0;          // 偶数组、奇数组的下标
    int last;                  // 上一个输出的值
    int first = 1;             // 是否是第一个输出

    // i 和 j 分别指向两组下一个没取的数。只要任何一组还有数，循环就继续。
    while (i < oucount || j < jicount) {
        int x;
        // 如果还有偶数就先取偶数
        if (i < oucount) {
            x = ou[i++];
        } 
        // 偶数用完了，只能取奇数
        else {               
            x = ji[j++];
        }

        // 去重
        // 首项直接打印，后续值与上次打印的值相同时跳过。
        if (first || x != last) {
            if (!first) 
            {
                printf(" ");
            }
            printf("%d", x);
            last = x;
            first = 0;
        }

        // 再取奇数（如果还有）
        // 取完第一个值后，奇数组还有数就再取一个，沿用同一套比较和输出规则。
        if (j < jicount) {
            x = ji[j++];
            if (first || x != last) {
                if (!first) printf(" ");
                printf("%d", x);
                last = x;
                first = 0;
            }
        }
    }

    printf("\n");
    return 0;
}