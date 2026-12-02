/**
 * @file
 * @brief 运行交互式反应时间实验，并读写本地文本成绩。
 */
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
    // 只有 records 的前 count 项是有效成绩，由载入和追加路径维护。
    Record records[MAX_RECORDS];
    int count;
    int choice;

    // 随机数种子：用于随机等待时间
    srand((unsigned int)time(NULL));

    // 1. 启动时从 score.txt 读入历史成绩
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

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input, please try again.\n");
            clear_input_buffer();
            continue;
        }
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
            // 菜单数字后的残留输入已清理，这里读入保存确认行的第一个字符。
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
    // 两个端点均计入随机范围，调用方保证 min_s 小于或等于 max_s。
    int delay = rand() % (max_s - min_s + 1) + min_s;
// Windows Sleep 接收毫秒，POSIX sleep 接收秒。
#ifdef _WIN32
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
    // 此实现使用 C 库的 clock 计数；它的时间语义取决于运行环境。
    start = clock();

    // 等待玩家按下 Enter（读到 '\n' 结束）
    while ((ch = getchar()) != '\n' && ch != EOF)
    {
        // 什么也不做，只是等待回车
    }

    // 读到换行或 EOF 都会结束等待，并进入时间差计算。
    end = clock();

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
    for(count=0;count<max_count;)
    {
        // 读取宽度给三个字符串字段各留出了末尾终止符的空间。
        int quiet=fscanf(fptxt,"%19s %d %10s %8s", 
           rec[count].name, 
           &rec[count].ms, 
           rec[count].date,
           rec[count].time_str);

        // 只有完整读取四项才计入有效记录，遇到首条解析失败时结束加载。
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

    // 序号从 1 开始显示，数组仍按从 0 开始的下标访问。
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
    // 调用方需提供剩余记录容量，姓名输入占用的字节数须小于 name 的容量。
    // 获取名字
    printf("请输入名字(不含空格):\n");
    scanf("%s",rec[*count].name);
    clear_input_buffer();

    // 获取时间
    rec[*count].ms = ms;
    time_t t = time(NULL);
    struct tm *tm_info = localtime(&t);
    // 本地时间的年份从 1900 开始计数，月份从 0 开始计数，记录前转换为自然日期。
    sprintf(rec[*count].date, "%04d-%02d-%02d", tm_info->tm_year + 1900, tm_info->tm_mon + 1, tm_info->tm_mday);
    sprintf(rec[*count].time_str,"%02d:%02d:%02d",tm_info->tm_hour,tm_info->tm_min,tm_info->tm_sec);

    // 追加模式保留已有记录。当前实现仅在文件打开失败时返回写入错误。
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
    // 递增有效记录数后，新记录才会出现在内存成绩列表中。
    (*count)++;
    return 1;

}
