/**
 * @file
 * @brief 按姓名或学号查找两位学生，并比较其性别字段。
 */
#include <stdio.h>
#include <string.h>

// 学号作为字符串保存，以保留可能存在的前导零。
typedef struct{
    char name[25];
    char number[15];
    char gender;
}student;

int main()
{
    student stu[1005];
    int n;
    scanf("%d",&n);
    for(int i=0;i<n;i++)
    {
        scanf("%s %s %c",stu[i].name,stu[i].number,&stu[i].gender);
    }

    int m;
    scanf("%d",&m);
    for(int i=0;i<m;i++)
    {
        char info1[25];
        char info2[15];
        scanf("%s %s",info1,info2);
        // 零值是未匹配的初始标记。查询依赖标识能够唯一匹配已录入记录。
        char gender1=0;
        char gender2=0;
        // 扫描遇到匹配时更新对应字段，同一查询标识反复匹配时保留最后一次结果。
        for(int j=0;j<n;j++)
        {
            if(!strcmp(info1,stu[j].name)|| !strcmp(info1,stu[j].number))
            {
                gender1=stu[j].gender;
            }
            if(!strcmp(info2,stu[j].name)|| !strcmp(info2,stu[j].number))
            {
                gender2=stu[j].gender;
            }
        }

        // 按性别字段是否相同输出 N 或 Y，未匹配的零值也参加此比较。
        if(gender1==gender2)
        {
            printf("N\n");
        }
        else{
            printf("Y\n");
        }

    }

    return 0;

}