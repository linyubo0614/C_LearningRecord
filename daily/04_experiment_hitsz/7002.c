// 找出兴趣值排在前 k 位的元素，输出它们在读入顺序中的位置，位置从 0 开始。
#include <stdio.h>

// 函数原型声明(函数的具体实现需要你在文件末尾完成)
void find_top_k_index(int *interest, int n, int k, int *top_k_index);

int main() {
    int n;
    scanf("%d", &n);
    int k;
    scanf("%d", &k);
    int interest[100];
    for (int i = 0; i < n; i++) {
        scanf("%d", &interest[i]);
    }
    // 传入结果数组让函数填写。前 k 项有效，调用时需要保证 1 <= k <= n。
    int top_k_index[100];  // 其长度固定为 100，但实际上只需将返回结果写入到其前 k 个元素即可
    find_top_k_index(interest, n, k, top_k_index);
    for (int i = 0; i < k; i++) {
        if (i > 0) {
            printf(" ");
        }
        printf("%d", top_k_index[i]);
    }
    printf("\n");
    return 0;
}

// 你需要实现的函数
void find_top_k_index(int *interest, int n, int k, int *top_k_index) {
    // 先把最早出现的k个存满，只存位置编号，不存 兴趣值 
    for (int i = 0; i < k; i++) {
        top_k_index[i] = i;
    }

    // 对前 k 个索引按兴趣值降序排序
    for (int i = 0; i < k - 1; i++) 
    {
        // 相邻的两个候选若左边分数小，就交换它们的位置。每一轮把较小的候选往右推。
        // 冒泡排序
        for (int j = 0; j < k - 1 - i; j++) 
        {
            if (interest[top_k_index[j]] < interest[top_k_index[j + 1]]) {
                int temp = top_k_index[j];
                top_k_index[j] = top_k_index[j + 1];
                top_k_index[j + 1] = temp;
            }
        }
    }

    // 候选按高分到低分排列。候选表的末项最容易被后来的人超过。
    for (int i = k; i < n; i++) 
    {
        if (interest[i] > interest[top_k_index[k-1]]) 
        {
            top_k_index[k-1] = i;

            // 新候选先放在末尾，再和左边的人比较。比左边分数高就向前换一格，直到位置合适，满足降序
            for (int j = k-1; j > 0; --j) 
            {
                if (interest[top_k_index[j]]>interest[top_k_index[j - 1]])
                {
                    int t = top_k_index[j];
                    top_k_index[j] = top_k_index[j - 1];
                    top_k_index[j - 1] = t;
                } 
                else 
                {
                    break;
                }
            }
        }
    }
}