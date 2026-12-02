/**
 * @file
 * @brief 计算只含 1、2、3 的序列变为升序所需的最少交换次数。
 */
#include <stdio.h>

#define MAXN 1005

int main(void) {
    int n;
    int a[MAXN];
    int sorted[MAXN];
    // 计数以元素值直接做下标，输入值域为 1 至 3。
    int count[4] = {0};

    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &a[i]);
        count[a[i]]++;
    }

    // 目标数组
    int index = 0;
    for (int value = 1; value <= 3; value++) 
    {
        for (int i = 0; i < count[value]; i++)
        {
            sorted[index++] = value;
        }
    }

    // 错位
    // mis[x][y] 表示目标值为 y 的位置上当前放了 x 的数量。
    int mis[4][4] = {0};
    for (int i = 0; i < n; i++) {
        if (a[i] != sorted[i]) {
            mis[a[i]][sorted[i]]++;
        }
    }

    int ans = 0;

    // 先把能两两互换的交换了（两两互换收益最高）
    int pairs[3][2] = 
    {
        {1, 2},
        {1, 3},
        {2, 3}
    };

    for (int p=0;p<3;p++)
    {
        int x=pairs[p][0];
        int y=pairs[p][1];

        // 取出较小的
        // 两种方向的错位每配对一次，就能用一次交换修正两个位置。
        int t=mis[x][y]<mis[y][x]?mis[x][y]:mis[y][x];
        ans+=t;

        mis[x][y]-=t;
        mis[y][x]-=t;
    }
    int remaining=0;
    for (int i=1;i<=3;i++)
    {
        for (int j=1;j<=3;j++)
        {
            if (i!=j)
            {
                remaining+=mis[i][j];
            }
        }
    }

    // 双向错位抵消后，剩余错位只能组成三元环，每个环需要两次交换。
    ans+=(remaining/3)*2;

    printf("%d\n",ans);
    return 0;
}