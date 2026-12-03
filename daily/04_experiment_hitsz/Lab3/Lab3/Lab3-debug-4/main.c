// 输入学生编号和分数，找到最高分，并同时给出拿到该分数的学生编号。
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

// score 和 num 的同一位置属于同一个学生。最后两个参数是结果变量的地址，用于把两个结果写回 main。
void FindMax(int score[],long num[],int n, int *pMaxScore, long *pMaxNum)
{
   int    i;
   // 先用第一位学生初始化结果，后面从第二位开始比较，所以至少要有一条记录。
   *pMaxScore = score[0];
   *pMaxNum = num[0];
   for (i=1; i<n; i++)
   {
	// 只在遇到更高分时，才同时替换分数和编号；并列时保留更早输入的人。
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
    for (i=0; i<n; i++)
    {
        scanf("%ld%d", &num[i], &score[i]); /* 字母d前为字母1 */
    }

    //FindMax(score, num, n, maxScore, maxNum); /* 按值调用函数。错误代码 */
    // 调用时写 &maxScore 和 &maxNum，让函数拿到能修改这两个变量的地址。
    FindMax(score, num, n, &maxScore, &maxNum);

    printf("maxScore = %d, maxNum = %ld\n", maxScore, maxNum);
    return 0;
}
