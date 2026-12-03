// 汉诺塔要求把一摞盘子从 A 柱搬到 C 柱，中间可以借用 B 柱。程序逐行打印搬法。
#include <stdio.h>

// 汉诺塔的递归实现
// n-盘子数，src-起始柱，tmp-辅助柱，tgt-目标柱
void hanoi(int n, char src, char tmp, char tgt) {
    //终止条件：如果只剩下一个盘子，直接移动到目标柱
    if (n == 1) {
        printf("Move disk from %c to %c\n", src, tgt);
        return;
    }

    //1. 把目标柱和辅助柱互换，也就是要想把n个盘子都拿到c，相当于先把n-1个都拿到b（这时候B是目标柱）
    // 当然，这里的拿，指的都是排列成从小到大的顺序
    // 再把第n个拿到c，最后退化成n-1个盘子的汉诺塔问题（这时候目标柱是C，起始柱是B）。形成递归
    // 先递归把上面的 n-1 个盘子从起始柱移到辅助柱。
    hanoi(n - 1, src, tgt, tmp);
    
    //2. 将最底下的第 n 个盘子，从起始柱移到目标柱
    printf("Move disk from %c to %c\n", src, tgt);
    
    //3. 将刚才移到辅助柱的 n-1 个盘子，移到最终目标目标柱
    // 最底下的大盘已经到了目标柱。最后从 B 把刚才暂放的盘子搬到 C。
    hanoi(n - 1, tmp, src, tgt);
}


int main() {
    int n;
    scanf("%d", &n);
    // if 后的分号让下面的花括号始终执行，输入必须为正数才能结束递归。
    if(n>=1 && n<=10);
    {
        hanoi(n, 'A', 'B', 'C');
    }
    return 0;
}