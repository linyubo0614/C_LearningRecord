/**
 * @file
 * @brief 从分数数组找最高分，并通过指针写回对应学号。
 */
#include <stdio.h>
#include <stdlib.h>
#define N 100  // 定义数组大小

/*错误代码
void FindMax(int score[],long num[],int n, int pMaxScore, long pMaxNum)
{
   int    i;
   pMaxScore = score[0];
   pMaxNum = num[0];
   for (i=1; i<n; i++)
   {
	if (score[i] > pMaxScore)
	{
      	  pMaxScore = score[i];
   	  pMaxNum = num[i];
    	}
   }
}
*/

/**
 * @param score 分数数组。
 * @param num 与 score 按相同下标对应的学号数组。
 * @param n 有效记录数，调用方保证至少一条记录。
 * @param[out] pMaxScore 最高分输出地址。
 * @param[out] pMaxNum 最高分对应学号的输出地址。
 */
void FindMax(int score[],long num[],int n, int *pMaxScore, long *pMaxNum)
{
   int    i;
   *pMaxScore = score[0];
   *pMaxNum = num[0];
   // 后续记录须严格超过当前最高分才会更新，并列时保留先出现的记录。
   for (i=1; i<n; i++)
   {
	if (score[i] > *pMaxScore)
	{
      	  *pMaxScore = score[i];
   	  *pMaxNum = num[i];
    	}
   }
}


int main()
{
    int score[N], maxScore;
    int n, i;
    long num[N], maxNum;
    printf("How many students?");
    scanf("%d", &n);
    printf("Input student's ID and score:\n");
    // 两个数组的同一下标共同表示一条记录，输入人数须在 1 至 N 之间。
    for (i=0; i<n; i++)
    {
        scanf("%ld%d", &num[i], &score[i]); /* 字母d前为字母1 */
    }

    //FindMax(score, num, n, maxScore, maxNum); /* 按值调用函数。错误代码 */
    // 取两个结果变量的地址，让函数同时更新调用方的分数和学号。
    FindMax(score, num, n, &maxScore, &maxNum);

    printf("maxScore = %d, maxNum = %ld\n", maxScore, maxNum);
    return 0;
}
