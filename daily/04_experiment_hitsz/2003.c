/**
 * @file
 * @brief 输出闭区间内相差 2 的素数对及其数量。
 */
//孪生素数问题

#include <stdio.h>
#include <math.h>

// 判断一个数是否为素数，是返回1，否返回0
int is_prime(int num) {
    if (num <= 1) return 0;
    if (num == 2) return 1;
    if (num % 2 == 0) return 0; // 排除偶数
    
    // 任何数分解成两个数之积，必定有其中一个小于该数的根号（反证很容易证明）
    // 偶数已单独处理，试除阶段仅检查可能的奇因子。
    for (int i = 3; i <= (int)sqrt(num); i += 2) {
        if (num % i == 0) return 0;
    }
    return 1;
}

int main() {
    int c, d;

    // 逗号是必需分隔符，两个端点均读到后才处理。
    if (scanf("%d,%d", &c, &d) == 2) {
        int count = 0;
        // 遍历区间
        // 令较小成员最多到 d - 2，保证较大成员 i + 2 仍在区间内。
        for (int i = c; i <= d - 2; i++) {
            if (is_prime(i) && is_prime(i + 2)) {
                printf("(%d,%d)", i, i + 2);
                count++;
            }
        }
        // 输出数量
        // 先结束数对所在行，再单独输出数量，即使没有数对也保留首行。
        printf("\n%d\n", count);
    }
    return 0;
}