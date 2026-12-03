// 数组只含 1、2、3。程序计算把它们排成升序，至少要交换多少对位置。
#include <stdio.h>

#define MAXN 1005

int main(void) {
    int n;
    int a[MAXN];
    int sorted[MAXN];
    // count[1]、count[2]、count[3] 分别记录三种数字出现的次数。
    int count[4] = {0};

    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &a[i]);
        count[a[i]]++;
    }

    // 目标数组
    int index = 0;
    // 按照计数先写所有的 1，再写 2 和 3，就得到最终应该排成的样子。
    for (int value = 1; value <= 3; value++) 
    {
        for (int i = 0; i < count[value]; i++)
        {
            sorted[index++] = value;
        }
    }

    // 错位
    // mis[x][y] 记录当前位置放着 x、实际需要 y 的数量。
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
        // 配对两种方向相反的错位，每交换一次就修正两个位置。
        int t=mis[x][y]<mis[y][x]?mis[x][y]:mis[y][x];
        ans+=t;

        mis[x][y]-=t;
        mis[y][x]-=t;
    }
    // 从两个方向里扣除已经配对的位置后，把还错着的位置加起来。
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

    // 剩余错位每三个组成一组，每组需要交换两次。
    ans+=(remaining/3)*2;

    printf("%d\n",ans);
    return 0;
}