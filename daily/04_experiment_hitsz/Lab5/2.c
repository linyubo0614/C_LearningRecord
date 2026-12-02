/**
 * @file
 * @brief 对照含指针成员的结构体赋值与字符串深拷贝。
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// 结构体内只保存姓名地址，姓名字符位于独立存储位置。
struct person_
{
    char *name;
    int age;
};

/**
 * @brief 打印对象地址、姓名字符地址和 age 成员地址。
 * @param person 有效的结构体地址，name 指向已终止的字符串。
 */
void print_struct(struct person_ *person)
{
    printf("addr=%p,addr_name=%p,addr_age=%p\t\tname:%s\t\tage:%d\n", person, person->name, &person->age, person->name, person->age);
}

int main()
{
    printf("value assign\n\n");
    printf("before value assign\n");
    struct person_ person1 = {"A", 1};
    struct person_ person2 = {"B", 2};
    print_struct(&person1);
    print_struct(&person2);
    printf("after value assign\n");
    // 浅拷贝
    // 成员逐项复制后，两个 name 保存同一个地址，age 各自保存在对象内部。
    person1 = person2;
    print_struct(&person1);
    print_struct(&person2);
    // 深拷贝
    // 分配字符存储时加 1 为字符串终止符留出空间。
    person1.name = malloc(strlen(person2.name)+1);
    strcpy(person1.name, person2.name);
    person1.age = person2.age;
    // 深拷贝后两个名字的内容相同，地址指向各自的字符存储。
    print_struct(&person1);
    print_struct(&person2);
    return 0;
}
