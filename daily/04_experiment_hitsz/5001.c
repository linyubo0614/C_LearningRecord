// 给每位学生去掉一个最高分和一个最低分，求剩余分数的平均值，再找所有学生中最高的平均分。
#include <stdio.h>

// 结构体把同一学生的原始分和算出的平均分放在一起。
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

    // 为了方便起见学生从第 1 个数组位置开始使用，每人至少 3 个评委，最多 25 个。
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
        // 先把该学生的第一份打分当作最高和最低初始化，再逐个检查是否需要更新。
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
        // 总分减去最高分和最低分，再除以剩余评委数，保留小数。
        stu[i].final_score=(double)(sum-max_score-min_score)/(m-2);
        
    }


    // 找最大~
    // 先用第一名学生的平均分初始化，遇到更大的就替换。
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