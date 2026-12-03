// 用生日字段演示两种保存方式：开头注释中的版本直接保存日期，正在执行的版本保存日期对象的地址。
/*
#include <stdio.h>

typedef struct date
{
    int year;
    int month;
    int day;
} DATE;

typedef struct student
{
    long studentID;
    char studentName[10];
    char studentSex;
    DATE birthday;       // ← 结构体类型成员（不是指针）
    int score[4];
} STUDENT;

int main()
{
    STUDENT stu1;

    stu1.studentID = 100310121;

    // 访问嵌套结构体成员 → 用 .
    stu1.birthday.year  = 1991;
    stu1.birthday.month = 5;
    stu1.birthday.day   = 19;

    printf("Birthday: %d-%02d-%02d\n",
           stu1.birthday.year,
           stu1.birthday.month,
           stu1.birthday.day);
    return 0;
}
*/
#include <stdio.h>
#include <stdlib.h>

typedef struct date
{
    int year;
    int month;
    int day;
} DATE;

typedef struct student
{
    long studentID;
    char studentName[10];
    char studentSex;
    // birthday 只保存地址。真正的年、月、日需要放在另外一个 DATE 对象里。
    DATE *birthday;      // ← 结构体指针成员
    int score[4];
} STUDENT;

int main()
{
    STUDENT stu1;

    // 为指向的结构体分配内存
    // malloc 为这个 DATE 对象申请空间，并把它的地址交给 birthday。
    stu1.birthday = (DATE *)malloc(sizeof(DATE));

    // 结构体指针 → 用 ->
    // 先用点号取出学生的 birthday 地址，再用箭头去设置该地址所指的年、月、日。
    stu1.birthday->year  = 1991;
    stu1.birthday->month = 5;
    stu1.birthday->day   = 19;

    //错误写法
    /*
    printf("Birthday: %d-%02d-%02d\n",
           stu1.birthday.year,
           stu1.birthday.month,
           stu1.birthday.day);
    */
    //正确写法

    printf("Birthday: %d-%02d-%02d\n",
       stu1.birthday->year,
       stu1.birthday->month,
       stu1.birthday->day);


    // 打印后已经用不到这块日期内存，free 把它归还。
    free(stu1.birthday);
    return 0;
}
