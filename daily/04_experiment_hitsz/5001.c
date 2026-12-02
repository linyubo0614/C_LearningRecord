/**
 * @file
 * @brief 计算每位学生的去极值平均分，输出其中的最高分。
 */
#include <stdio.h>

// 每条记录保留原始评委打分和用于最终比较的平均分。
typedef struct
    {
        int score[25];
        float final_score;
    } student;

int main()
{
    // 学生人数
    int n;
    // 评委人数
    int m;
    scanf("%d %d",&n,&m);

    // 输入约定至少 1 位学生、至少 3 位评委，且人数须落在数组容量内。
    // 学生使用从 1 开始的下标，评委分数使用从 0 开始的下标。
    student stu[105];
    for(int i=1;i<=n;i++)
    {
        int sum=0;
        // 录入所有打分
        for(int j=0;j<m;j++)
        {
            scanf("%d",&stu[i].score[j]);
            sum+=stu[i].score[j];
        }

        // 找出最高分和最低分
        int max_score=stu[i].score[0];
        int min_score=stu[i].score[0];
        for(int k=0;k<m;k++)
        {
            if((stu[i].score[k])>max_score){
                max_score=stu[i].score[k];
            }

            if((stu[i].score[k])<min_score)
            {
                min_score=stu[i].score[k];
            }
        }
        // 最高分和最低分各扣一次。转换为 double 后再做除法，保留小数部分。
        stu[i].final_score=(double)(sum-max_score-min_score)/(m-2);
        
    }


    // 用第一位学生的结果初始化最大值，随后扫描其余有效结果。
    float final_max=stu[1].final_score;
    for(int i=1;i<=n;i++)
    {
        if(stu[i].final_score>final_max)
        {
            final_max=stu[i].final_score;
        }
    }

    printf("%.2f",final_max);
}