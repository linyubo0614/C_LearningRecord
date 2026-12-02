/**
 * @file
 * @brief 按兴趣值筛选前 k 个元素并返回其原数组下标。
 */
#include <stdio.h>

// 函数原型声明(函数的具体实现需要你在文件末尾完成)
/**
 * @param interest 长度为 n 的兴趣值数组。
 * @param n 输入元素数。
 * @param k 需保留的元素数，调用方保证 1 <= k <= n。
 * @param top_k_index 容量至少为 k 的输出数组，写入从 0 开始的原下标。
 */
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
    for (int i = 0; i < k; i++) {
        top_k_index[i] = i;
    }

    // 对前 k 个索引按兴趣值降序排序
    for (int i = 0; i < k - 1; i++) 
    {
        for (int j = 0; j < k - 1 - i; j++) 
        {
            // 仅在严格小于时交换，保留初始候选中同分元素的相对顺序。
            if (interest[top_k_index[j]] < interest[top_k_index[j + 1]]) {
                int t = top_k_index[j];
                top_k_index[j] = top_k_index[j + 1];
                top_k_index[j + 1] = t;
            }
        }
    }

    // 候选表始终按兴趣值降序排列，所以末项就是当前入选阈值。
    for (int i = k; i < n; i++) 
    {
        // 新分数必须严格超过阈值才可替换末项。同分候选已经在表中时，后来的同分元素无法挤掉它。
        if (interest[i] > interest[top_k_index[k-1]]) 
        {
            top_k_index[k-1] = i;

            // 替换发生在末尾，其余项此前已有序，只需让新下标向前移动。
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