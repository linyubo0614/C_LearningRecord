// 两个人的姓名可以指向同一段字符，也可以拥有内容相同的两份字符。程序通过打印地址展示区别。
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct person_
{
    char *name;
    int age;
};

void print_struct(struct person_ *person)
{
    // 依次显示结构体所在地址、姓名指向的地址、age 自己的地址，再显示实际内容。
    printf("addr=%p,addr_name=%p,addr_age=%p\t\tname:%s\t\tage:%d\n", person, person->name, &person->age, person->name, person->age);
}

int main()
{
    printf("value assign\n\n");
    printf("before value assign\n");
    // 开始时两个人指向不同的字符串，年龄也分别存放在它们各自的结构体里。
    struct person_ person1 = {"A", 1};
    struct person_ person2 = {"B", 2};
    print_struct(&person1);
    print_struct(&person2);
    printf("after value assign\n");
    // 浅拷贝
    // 整份赋值会复制年龄，也会复制姓名地址。两个人的结构体仍在不同位置，但姓名会指向同一字符串。
    person1 = person2;
    print_struct(&person1);
    print_struct(&person2);
    // 深拷贝
    // 先给 person1 的姓名另找一块空间。strlen 不包含字符串结束符，所以还要多申请一个字节。
    person1.name = malloc(strlen(person2.name)+1);
    // 把 person2 的姓名字符复制到新空间。这样两个名字内容一样，但打印出来的姓名地址不同。
    strcpy(person1.name, person2.name);
    person1.age = person2.age;
    print_struct(&person1);
    print_struct(&person2);
    return 0;
}
