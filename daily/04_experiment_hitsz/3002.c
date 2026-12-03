// 每次读入一组人数，优先给他们安排一段连在一起的座位。找不到整段时，就从号码最小的空座开始分配。
#include <stdio.h>

int main(void) {
    // 购票次数
    int m;
    if (scanf("%d", &m) != 1) return 0;

    // 表示座位是否已占用
    // 设置为21，0占位
    // 座位行号从 1 到 20，所以第 0 行不用。每行有 5 个位置，0 表示空座，1 表示已占。
    int occupied[21][5] = {0};
    char names[5] = {'A', 'B', 'C', 'D', 'F'};

    // 占座表放在循环外，前一组预约过的位置对后一组仍然是已占状态。
    // 对于m次买票，每次买k张
    for (int q = 0; q < m; q++) {
        int k;
        scanf("%d", &k);

        int found = 0;
        // 连坐的第一个行列
        int startRow;
        int startCol;

        // 1.优先找同一排连续 k 个空座位
        for (int r = 1; r <= 20 && !found; r++) 
        {
            // 控制起始下标，使 k 个连续位置都落在本排。
            // 检索到5-k就行，如果s=6-k，那就只剩下k-1个空位了，不可能坐得下
            for (int s = 0; s <= 5 - k; s++) 
            {
                int ok = 1;
                for (int t = 0; t < k; t++) 
                {
                    // 如果这些座位有某个已经被占据了，那就break
                    if (occupied[r][s + t]) 
                    {
                        ok = 0;
                        break;
                    }
                }
                // 找到第一段全空的座位就记住它（后面用于登记占位表）。found 让外层也停止继续找。
                if (ok) {
                    startRow = r;
                    startCol = s;
                    found = 1;
                    break;
                }
            }
        }

        // 一条订单的第一个座位号直接打印，后面的才在前面加一个空格。
        int printed = 0;

        // 找到了登记占位表，并且打印
        if (found) 
        {
            // 安排在同一排连续座位
            for (int t = 0; t < k; t++) {
                occupied[startRow][startCol + t] = 1;
                if (printed) 
                {
                    printf(" ");
                }
                printf("%d%c", startRow, names[startCol + t]);
                printed = 1;
            }
        } 

        // 2.否则安排编号最小的 k 个空座位
        else 
        {
            // need 是还缺的座位数。每分配一个就减 1，减到 0 或所有座位都扫完就结束。
            int need = k;
            // 逐个检索空座位
            for (int r = 1; r <= 20 && need > 0; r++)
            {
                for (int s = 0; s < 5 && need > 0; s++) 
                {
                    if (!occupied[r][s]) 
                    {
                        occupied[r][s] = 1;
                        // 第一行的第一次输出前面没有空格
                        if (printed) 
                        {
                            printf(" ");
                        }
                        printf("%d%c", r, names[s]);
                        printed = 1;
                        need--;
                    }
                }
            }
        }

        printf("\n");
    }

    return 0;
}