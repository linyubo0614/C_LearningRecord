// 找出区间内相差 2 的素数对，并输出数量。
//孪生素数问题

#include <stdio.h>
#include <math.h>

// 判断一个数是否为素数，是返回1，否返回0
int is_prime(int num) {
    // 先处理 1 及以下、2、其他偶数。后面的循环只需要处理大于 2 的奇数。
    if (num <= 1) return 0;
    if (num == 2) return 1;
    if (num % 2 == 0) return 0; // 排除偶数
    
    // 任何数分解成两个数之积，必定有其中一个小于该数的根号（反证很容易证明）
    // 合数的一对因数中至少一个不超过平方根。这里只检查奇数，因为偶数已经排除。
    for (int i = 3; i <= (int)sqrt(num); i += 2) {
        if (num % i == 0) return 0;
    }
    return 1;
}

int main() {
    int c, d;

    // scanf 返回 2 说明按“整数,整数”的格式读到了两个端点。
    if (scanf("%d,%d", &c, &d) == 2) {
        int count = 0;
        // 遍历区间
        // 每次把 i 当作较小成员。i 最多到 d-2，才能保证它的搭档也在范围内。
        for (int i = c; i <= d - 2; i++) {
            if (is_prime(i) && is_prime(i + 2)) {
                printf("(%d,%d)", i, i + 2);
                count++;
            }
        }
        // 输出数量
        printf("\n%d\n", count);
    }
    return 0;
}