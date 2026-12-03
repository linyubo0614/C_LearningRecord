// 保存一批学生信息，每次接收两个姓名或学号，判断匹配出的性别是否相同。
// 判断能否共舞
#include <stdio.h>
#include <string.h>

// 每条记录把姓名、学号和性别放在一起。学号用字符串保存，开头的 0 不会丢。
typedef struct{
    char name[25];
    char number[15];
    char gender;
}student;

int main()
{
    // 1005个学生
    student stu[1005];
    int n;
    scanf("%d",&n);
    for(int i=0;i<n;i++)
    {
        scanf("%s %s %c",stu[i].name,stu[i].number,&stu[i].gender);
    }

    int m;
    // m次查询，依次校验
    scanf("%d",&m);
    for(int i=0;i<m;i++)
    {
        char info1[25];
        char info2[25];
        scanf("%s %s",info1,info2);
        // 每组先用 0 表示还没匹配到。如果查询词匹配了多人，循环会保留最后一条的性别。
        char gender1=0;
        char gender2=0;
        // 找出对应的两个学生各自的性别
        for(int j=0;j<n;j++)
        {
            // strcmp 返回 0 表示相同，前面加 ! 表示本条件成立。两个比较任意一个成立就匹配。
            if(!strcmp(info1,stu[j].name)|| !strcmp(info1,stu[j].number))
            {
                gender1=stu[j].gender;
            }
            if(!strcmp(info2,stu[j].name)|| !strcmp(info2,stu[j].number))
            {
                gender2=stu[j].gender;
            }
        }

        // 两个性别值相同输出 N，不同输出 Y。如果没找到，初始的 0 也会参加这次比较。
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