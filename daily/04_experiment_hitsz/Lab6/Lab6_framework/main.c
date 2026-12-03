// 这是一个测反应时间的小程序。等屏幕提示后按回车，可以把结果存进 score.txt，也可以从菜单查看分数。
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#ifdef _WIN32
#include <windows.h>    // Sleep()
#else
#include <unistd.h>     // sleep()
#endif

#define MAX_RECORDS 100
#define SCORE_FILE  "score.txt"

/* 一条成绩记录 */
// 一条成绩记录包含姓名、毫秒数、日期和时刻。日期、时刻都是字符串，所以各多留一格放结束符。
typedef struct
{
    char name[20];      // 姓名（不含空格）
    int  ms;                // 反应时间（毫秒）
    char date[11];      // 日期：YYYY-MM-DD 字符串（10+1）
    char time_str[9];   // 时间：HH:MM:SS 字符串（8+1）
} Record;

/* 函数声明 */
void clear_input_buffer(void);
int  load_records(Record rec[], int max_count);
void show_records(const Record rec[], int count);
int  play_game(void);
int add_record(Record rec[], int *count, int ms);
void wait_random_seconds(int min_s, int max_s);

int main(void)
{
    // records 能放 MAX_RECORDS 条成绩。count 说明从开头有多少项已经填好。
    Record records[MAX_RECORDS];
    int count;
    int choice;

    // 随机数种子：用于随机等待时间
    srand((unsigned int)time(NULL));

    // 1. 启动时从 score.txt 读入历史成绩
    // 启动先把旧成绩读入数组。文件不存在时，读取函数返回 0，菜单仍可以继续用。
    count = load_records(records, MAX_RECORDS);
    printf("Loaded %d records from %s.\n\n", count, SCORE_FILE);

    // 2. 菜单循环
    while (1)
    {
        printf("---------- Reaction Time Test ----------\n");
        printf("1. Start game\n");
        printf("2. Show records\n");
        printf("0. Quit\n");
        printf("Please choose: ");

        // 菜单要读整数。读取失败时丢掉这行输入，再重新显示菜单。
        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input, please try again.\n");
            clear_input_buffer();
            continue;
        }
        // 读到数字后，scanf 不会顺带消耗这一行末尾的回车，先清理它，后面才能正确等玩家按回车。
        clear_input_buffer();   // 吃掉行尾的回车

        if (choice == 0)
        {
            printf("Bye.\n");
            break;
        }

        if (choice == 1)
        {
            // 3. 玩一局游戏，得到反应时间 T（毫秒）
            int ms = play_game();
            if (ms < 0)
            {
                printf("Game failed, please try again.\n");
                continue;
            }

            printf("Save this record? (y/n): ");
            // getchar 只取一个字符，接着清理该行的剩余字符。只有 y 或 Y 会触发保存。
            int ch = getchar();
            clear_input_buffer();

            if (ch == 'y' || ch == 'Y')
            {
                // 4. 追加记录到内存和文件中
                if (add_record(records, &count, ms) == 1)
                    printf("Record saved.\n");
                else
                    printf("Failed to save record.\n");
            }
        }
        else if (choice == 2)
        {
            // 5. 查看成绩列表
            show_records(records, count);
        }
        else
        {
            printf("Invalid choice, please try again.\n");
        }

        printf("\n");
    }

    return 0;
}

/* 清空输入缓冲区：保证后面的 getchar 不会读到残留的回车 */
void clear_input_buffer(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
    {
        /* 丢弃多余字符 */
    }
}

/* 随机等待 min_s ~ max_s 秒 */
void wait_random_seconds(int min_s, int max_s)
{
    // 随机数取余会落在从 0 开始的范围，最后加 min_s 把它移到目标区间。
    int delay = rand() % (max_s - min_s + 1) + min_s;
#ifdef _WIN32
    // Windows 的 Sleep 用毫秒，所以下面乘 1000；另一个分支的 sleep 直接用秒。
    Sleep(delay * 1000);
#else
    sleep(delay);
#endif
}

/* 一局游戏：随机等待 + 计时
   返回反应时间（毫秒），出错时返回 -1 */
int play_game(void)
{
    int ch;
    clock_t start, end;
    double elapsed_ms;

    printf("\n(Waiting randomly, please do NOT press anything...)\n");
    wait_random_seconds(1, 3);

    printf("Now press Enter!\n");
    fflush(stdout);   // 确保提示立刻显示

    // 开始计时
    // clock 给出计时单位。它是否包含等待输入的时间取决于运行环境。
    start = clock();

    // 等待玩家按下 Enter（读到 '\n' 结束）
    // 输入普通字符时继续等。读到回车或输入结束时结束这一段等待。
    while ((ch = getchar()) != '\n' && ch != EOF)
    {
        // 什么也不做，只是等待回车
    }

    end = clock();

    // 用结束值减开始值，除以每秒的计时单位数，再乘 1000 得到毫秒。
    elapsed_ms = (double)(end - start) * 1000.0 / CLOCKS_PER_SEC;
    printf("Your reaction time: %.0f ms.\n", elapsed_ms);

    if (elapsed_ms < 0)
    {
        return -1;
    }
    return (int)(elapsed_ms + 0.5);  // 四舍五入
}

/* =========================================================
   TODO-1: load_records
   功能：
     从成绩文件 SCORE_FILE（文本格式）中读取历史记录，
     填充到记录数组 rec 中，并返回读取条数。

   参数：
     rec       - 记录数组（输出）；
     max_count - 数组容量上限。

   返回值：
     成功读取的记录条数（0 表示没有记录或文件不存在）。

   文件格式（每行）：
     name ms YYYY-MM-DD HH:MM:SS
     例如：Alice 320 2025-11-29 14:03:59
   ========================================================= */
int load_records(Record rec[], int max_count)
{

    int count = 0;
    // TODO-1: 在此处实现从文件读取记录到 rec[] 中的逻辑
    FILE* fptxt=fopen(SCORE_FILE,"r");
    if(fptxt==NULL)
    {
        printf("无法打开文件");
        return 0;
    }
    // 最多读满数组就停。count 始终指向下一条记录要放的位置。
    for(count=0;count<max_count;)
    {
        // 每条记录要读四项。字符串的读取宽度比数组容量少 1，为结尾留位置。
        int quiet=fscanf(fptxt,"%19s %d %10s %8s", 
           rec[count].name, 
           &rec[count].ms, 
           rec[count].date,
           rec[count].time_str);

        // 只有四项都成功读到才增加 count。某一项失败时停止，没读完整的记录不会显示。
        if(quiet==4)
        {
            count++;
        }
        else break;
    }
    fclose(fptxt);
    return count;
}

/* =========================================================
   TODO-2: show_records
   功能：
     以表格形式在屏幕上输出所有成绩记录。
     每行显示：编号、姓名、反应时间（毫秒）、记录时间。

   参数：
     rec   - 记录数组；
     count - 有效记录条数。

   返回值：
     无（void）。
   ========================================================= */
void show_records(const Record rec[], int count)
{
    // TODO-2: 在此处实现遍历数组并格式化输出的逻辑
    printf("%-6s %-12s %-15s %s\n", "编号", "姓名", "反应时间(ms)", "记录时间");
    printf("--------------------------------------------------\n");

    for(int i=0;i<count;i++)
    {
        printf("%-6d %-12s %-15d %-s %s\n",
               i + 1,
               rec[i].name,
               rec[i].ms,
               rec[i].date,
               rec[i].time_str);
    }
}

/* =========================================================
   add_record
  功能：
     向数组末尾追加一条新记录，并写入 score.txt。

   参数：
     rec[]   - 记录数组（输入 / 输出）
     count   - 当前记录数的指针
     ms      - 本次反应时间（毫秒）

   返回值：
     1   表示成功追加1条记录
    -1   表示发生异常（数组已满、输入错误、文件写入失败）
   ========================================================= */
int add_record(Record rec[], int *count, int ms)
{
    // TODO-3: 在此处实现追加记录并写入文件的逻辑
    // 新记录暂时写在第 *count 格。调用时需要还有空位，姓名也要能装入 name。
    // 获取名字
    printf("请输入名字(不含空格):\n");
    scanf("%s",rec[*count].name);
    clear_input_buffer();

    // 获取时间
    rec[*count].ms = ms;
    time_t t = time(NULL);
    struct tm *tm_info = localtime(&t);
    // 系统时间的年份从 1900 算起，月份从 0 开始，所以显示前要分别补上 1900 和 1。
    sprintf(rec[*count].date, "%04d-%02d-%02d", tm_info->tm_year + 1900, tm_info->tm_mon + 1, tm_info->tm_mday);
    sprintf(rec[*count].time_str,"%02d:%02d:%02d",tm_info->tm_hour,tm_info->tm_min,tm_info->tm_sec);

    // 用 a 打开表示从文件末尾追加，原有成绩继续保留。打不开文件时返回 -1。
    FILE *fptxt = fopen(SCORE_FILE, "a");
    if(fptxt==NULL)
    {
        printf("无法打开文件");
        return -1;
    }
    fprintf(fptxt, "%s %d %s %s\n", 
            rec[*count].name, 
            rec[*count].ms, 
            rec[*count].date, 
            rec[*count].time_str);

    fclose(fptxt);
    (*count)++;
    return 1;

}
