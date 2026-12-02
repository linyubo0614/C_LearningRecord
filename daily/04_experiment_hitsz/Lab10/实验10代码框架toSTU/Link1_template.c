/**
 * @file
 * @brief 以单链表管理本地歌单，支持文件导入、导出及交互播放。
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// 歌曲节点结构体
// 文本字段直接存储在节点内。id 是分配时生成的编号，与链表当前位置无关。
typedef struct Song {
    int id;
    char title[100];
    char artist[50];
    char filepath[300];
    struct Song* next;
} Song;

// 播放列表管理器
/**
 * @brief 记录歌单端点、当前选中节点和编号状态。
 * @details 空链表的 head 和 tail 均为空。非空时 tail->next 为空。
 * current 为空或指向仍在链表中的节点，song_count 等于链表节点数。
 */
typedef struct PlaylistManager{
    Song* head;
    Song* tail;
    Song* current;
    int song_count;
    int next_id;
} PlaylistManager;

// 函数声明
void init_playlist_manager(PlaylistManager* manager);                           // 初始化链表
int load_songs_from_file(PlaylistManager* manager, const char* filename);       // 从文件中读取到链表
void add_song(PlaylistManager* manager, const char* title, const char* artist,  // 人工增加音乐
              const char* filepath);
void display_playlist(PlaylistManager* manager);                                // 显示播放列表
int delete_songs_by_title(PlaylistManager* manager, const char* title);         // 删除指定名字的音乐
int play_song_by_title(PlaylistManager* manager, const char* title);            // 根据名字播放音乐
int export_playlist(PlaylistManager* manager, const char* filename);            // 导出播放列表
int play_song_random(PlaylistManager* manager);                                 // 随机播放音乐
int insert_song_at(PlaylistManager* manager, int position, const char* title, const char* artist, const char* filepath);    // 向指定位置添加音乐
void destroy_playlist(PlaylistManager* manager);                                // 清空列表

// linux/Mac 版本
// void play_audio(const char* filename) {
//     char command[256];
//     FILE *mp3File = fopen(filename, "rb");
//     if (!mp3File) {
//         printf("无法打开文件 %s\n", filename);
//         return;
//     }
//     else{
//         printf("Founded File!!");
//     }
//     snprintf(command, sizeof(command), "afplay \"%s\"", filename);
//     int ret = system(command);
//     if (ret != 0) {
//         printf("播放失败或中断，请检查文件格式是否支持。\n");
//     }
// }

// Windows 版本
/**
 * @param filename 以空字符结尾的本地音频路径。
 * @note 先检查文件是否可打开，再委托 Windows 启动关联播放器。
 */
void play_audio(const char* filename){
    char command[512];
    FILE *mp3File = fopen(filename, "rb");
    if (!mp3File) {
        printf("无法打开文件 %s\n", filename);
        return;
    }
    else{
        printf("Founded File!!");
    }
    fclose(mp3File);
    // start 在文件路径前接收一个空的窗口标题参数，以便保留带空格的路径。
    snprintf(command, sizeof(command), "start \"\" \"%s\"", filename);
    int ret = system(command);
    if (ret != 0) {
        printf("播放失败或中断，请检查文件格式是否支持。\n");
    }
    
    // 或者使用 Windows Media Player
    // sprintf(command, "wmplayer \"%s\"", filename);
    // system(command);
}

// 从文件中读取到链表
/**
 * @param manager 已初始化的歌单管理器，读入的节点追加到尾部。
 * @param filename 歌单文本路径。
 * @return 本次追加的条数，打开、解析、分配或读取出错时返回 -1。
 * @note 出错前已追加的节点继续由管理器持有。
 */
int load_songs_from_file(PlaylistManager* manager, const char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        perror(filename);
        return -1;
    }

    char line[512];
    int loaded = 0;

    while (fgets(line, sizeof line, file) != NULL) {
        // 去掉行尾换行符，跳过空行
        line[strcspn(line, "\r\n")] = '\0';
        if (line[0] == '\0') {
            continue;
        }

        // 按逗号拆出歌名、歌手和文件路径
        // 字段最大宽度按节点缓冲区留出终止符，end 用于核对整行是否已消费。
        // 格式以首两个逗号分隔字段，路径承接后续剩余字符。
        Song song = {0};
        int end = 0;
        if (sscanf(line, "%99[^,],%49[^,],%299[^\n]%n",
                   song.title, song.artist, song.filepath, &end) != 3
            || line[end] != '\0') {
            fprintf(stderr, "歌单格式错误：%s\n", line);
            fclose(file);
            return -1;
        }

        Song* node = malloc(sizeof *node);
        if (node == NULL) {
            fclose(file);
            return -1;
        }

        // 仅在字段解析和内存分配都成功后，才分配编号并准备接入新节点。
        *node = song;
        node->id = manager->next_id++;
        node->next = NULL;

        // 空链表就设置头指针，否则接到原来的尾节点后面
        if (manager->tail == NULL) {
            manager->head = node;
        } else {
            manager->tail->next = node;
        }
        manager->tail = node;
        manager->song_count++;
        loaded++;
    }

    if (ferror(file)) {
        fclose(file);
        return -1;
    }
    fclose(file);
    return loaded;
}


// 初始化播放管理器
/**
 * @brief 设置空歌单的初始状态，下一条歌曲的编号从 1 开始。
 */
void init_playlist_manager(PlaylistManager* manager){
    manager->head = NULL;
    manager->tail = NULL;
    manager->current = NULL;
    manager->song_count = 0;
    manager->next_id = 1;
}

// 1. 在链表末尾添加歌曲
// 追加复用位置插入，入口位置为当前歌曲数加 1。
void add_song(PlaylistManager *manager, const char *title, const char *artist,
              const char *filepath)
{
    insert_song_at(manager, manager->song_count + 1, title, artist, filepath);
}

// 2. 显示播放列表
// 显示顺序以链表为准，每行显示节点的固定编号而非位置序号。
void display_playlist(PlaylistManager* manager) {
    Song* song = manager->head;

    while (song != NULL) {
        printf("%d. %s - %s (%s)\n",
               song->id, song->title, song->artist, song->filepath);
        song = song->next;
    }
}
// 3. 删除歌曲
/**
 * @param title 用于精确匹配的标题，允许删除多个同名节点。
 * @return 本次删除的节点数。
 */
int delete_songs_by_title(PlaylistManager* manager, const char* title) {
    Song* prev_song = NULL;
    Song* current_song = manager->head;
    int deleted = 0;

    // prev_song 始终指向最近保留的节点，连续命中时保持原值。
    while (current_song != NULL) {
        // 记录下一首歌
        Song* next_song = current_song->next;

        // 删除current指向的歌
        if (strcmp(current_song->title, title) == 0)
        {
            // 如果删第一首歌
            if (prev_song == NULL)
            {
                manager->head = next_song;
            } 
            else
            {
                // 前一个指针跨过current指向next
                prev_song->next = next_song;
            }

            // 删最后一首歌
            if (current_song == manager->tail) {
                manager->tail = prev_song;
            }

            // 删除当前选中节点时，将 current 移向后继，尾节点无后继时置空。
            if (current_song == manager->current) {
                manager->current = next_song;
            }

            free(current_song);
            manager->song_count--;
            deleted++;
        } 
        else
        {
            prev_song = current_song;
        }

        current_song = next_song;
    }

    return deleted;
}

// 4. 播放歌曲
/**
 * @return 找到首个同名节点并调用播放器时返回 1，找不到返回 0。
 * @note 播放器启动结果由 play_audio 单独报告。
 */
int play_song_by_title(PlaylistManager* manager, const char* title) {
    Song* song = manager->head;

    while (song != NULL) {
        // 找到对应歌曲
        if (strcmp(song->title, title) == 0)
        {
            // 更新指针
            manager->current = song;
            play_audio(song->filepath);
            return 1;
        }
        song = song->next;
    }

    printf("未找到歌曲：%s\n", title);
    return 0;
}

// 5. 将播放列表保存到文件
/**
 * @param filename 导出目标路径，以写入模式覆盖旧内容。
 * @return 写入的歌曲数，打开、写入或关闭失败时返回 -1。
 */
int export_playlist(PlaylistManager* manager, const char* filename) {
    FILE* file = fopen(filename, "w");
    // 打开失败
    if (file == NULL)
    {
        perror(filename);
        return -1;
    }

    int exported = 0;
    // 循环保存
    for (Song* song = manager->head; song != NULL; song = song->next)
    {
        // 导出字段顺序与加载器相同。节点编号和当前选择仅属于内存状态。
        if (fprintf(file, "%s,%s,%s\n",
                    song->title, song->artist, song->filepath) < 0) {
            perror(filename);
            fclose(file);
            return -1;
        }
        exported++;
    }

    // 关闭流时可能才报告缓冲写入错误，成功条数在关闭成功后返回。
    if (fclose(file) == EOF) {
        perror(filename);
        return -1;
    }

    // 返回保存的播放列表数目
    return exported;
}

// 6. 随机播放歌曲（非必做）
/**
 * @return 歌单为空时返回 0，完成选曲并调用播放器时返回 1。
 */
int play_song_random(PlaylistManager* manager) {
    if (manager->song_count == 0) {
        puts("播放列表为空");
        return 0;
    }

    // 歌曲数较多时，多取几次随机数以覆盖所有位置。
    const unsigned long long base = RAND_MAX + 1ULL;
    unsigned long long random_value = (unsigned int)rand();
    for (unsigned long long range = base;
         range < (unsigned int)manager->song_count; range *= base) {
        random_value = random_value * base + (unsigned int)rand();
    }

    // 随机值转换为从 0 开始的链表位置，再从头沿 next 前进。
    int index = (int)(random_value % (unsigned int)manager->song_count);
    Song* song = manager->head;
    for (int i = 0; i < index; i++) {
        song = song->next;
    }

    manager->current = song;
    printf("随机选中：%s\n", song->title);
    play_audio(song->filepath);
    return 1;
}

// 7. 在指定位置插入歌曲（非必做）
/**
 * @param position 从 1 开始的插入位置，song_count + 1 表示追加。
 * @return 接入节点成功返回 1，位置无效或分配失败返回 0。
 */
int insert_song_at(PlaylistManager* manager, int position, const char* title, 
                   const char* artist, const char* filepath) {
    if (position < 1 || position > manager->song_count + 1) {
        printf("插入位置必须在 1 到 %d 之间\n", manager->song_count + 1);
        return 0;
    }

    Song* node = malloc(sizeof *node);
    if (node == NULL) {
        fputs("分配歌曲节点失败\n", stderr);
        return 0;
    }

    // 将输入复制到节点自有缓冲区，以便节点在调用方的字符串失效后仍可使用。
    snprintf(node->title, sizeof node->title, "%s", title);
    snprintf(node->artist, sizeof node->artist, "%s", artist);
    snprintf(node->filepath, sizeof node->filepath, "%s", filepath);
    node->id = manager->next_id++;

    if (position == 1) {
        node->next = manager->head;
        manager->head = node;
    } else {
        // 尾插可直接使用 tail。中间插入需要从头定位前驱。
        Song* prev_song = manager->tail;
        if (position <= manager->song_count) {
            prev_song = manager->head;
            for (int i = 1; i < position - 1; i++) {
                prev_song = prev_song->next;
            }
        }
        node->next = prev_song->next;
        prev_song->next = node;
    }

    // 新节点无后继时成为新尾节点，包括空表中的首次插入。
    if (node->next == NULL) {
        manager->tail = node;
    }
    manager->song_count++;
    return 1;
}

// 8. 销毁整个链表（非必做）
/**
 * @brief 释放全部歌曲节点，并将管理器恢复为空歌单的初始状态。
 */
void destroy_playlist(PlaylistManager* manager) {
    Song* current = manager->head;
    while (current != NULL) {
        // 先暂存后继地址，释放当前节点后只通过暂存地址继续遍历。
        Song* next = current->next;
        free(current);
        current = next;
    }
    init_playlist_manager(manager);
}

void display_menu() {
    printf("\n");
    printf("链表音乐播放器管理器\n");
    printf("==========================================\n");
    printf("1. 人工添加歌曲\n");
    printf("2. 显示播放列表\n");
    printf("3. 删除歌曲 (按标题)\n");
    printf("4. 播放歌曲 (按标题)\n");
    printf("5. 导出歌单\n");
    printf("6. 随机播放歌曲(非必做)\n");
    printf("7. 在指定位置添加歌曲(非必做)\n");
    printf("8. 清空播放列表(非必做)\n");
    printf("0. 退出程序\n");
    printf("==========================================\n");
    printf("请选择操作 (0-8): ");
}



// 清除输入缓冲区
// 菜单混用 scanf 与 fgets，此函数丢弃当前行余下字符直至换行或 EOF。
void clear_input_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// 获取用户输入的字符串
/**
 * @param buffer 调用方提供的可写空间。
 * @param size 缓冲区的总字节数。
 * @param prompt 读取前显示的提示。
 * @pre 输入流可读取下一行。
 */
void get_user_input(char* buffer, int size, const char* prompt) {
    printf("%s", prompt);
    fgets(buffer, size, stdin);
    // 去除换行符
    size_t len = strlen(buffer);
    if (len > 0 && buffer[len-1] == '\n') {
        buffer[len-1] = '\0';
    }
}

// 主函数 - 交互式程序
int main() {
    PlaylistManager manager;
    init_playlist_manager(&manager);
    srand((unsigned int)time(NULL));
    // 示例歌单路径以进程当前工作目录为基准。即使导入失败，仍进入交互菜单。
    load_songs_from_file(&manager,"song_list.txt");

    printf("=== 链表音乐播放器管理器 ===\n");
    printf("已加载 %d 首示例歌曲\n", manager.song_count);

    int choice;
    char input[100];

    do {
        display_menu();

        if (scanf("%d", &choice) != 1) {
            printf("无效输入，请输入数字\n");
            clear_input_buffer();
            continue;
        }
        clear_input_buffer();

        // 数字菜单读完后已消费行尾残留，文本命令可从下一行开始读取。
        switch (choice) {
            case 1: {               // 添加歌曲
                char title[100], artist[50], filepath[300];
                float duration;

                get_user_input(title, sizeof(title), "请输入歌曲标题: ");
                get_user_input(artist, sizeof(artist), "请输入作者: ");
                get_user_input(filepath, sizeof(filepath), "请输入歌曲路径: ");
                clear_input_buffer();

                add_song(&manager, title, artist, filepath);
                break;
            }
            case 2:{                // 显示播放列表 (正向)
                display_playlist(&manager);
                break;
            }
            case 3: {               // 删除歌曲 (按标题)
                char title[100];
                get_user_input(title, sizeof(title), "请输入要删除的歌曲标题: ");
                delete_songs_by_title(&manager, title);
                break;
            }
            case 4: {                 // 按歌曲名播放歌曲
                char title[100];
                get_user_input(title, sizeof(title), "请输入要播放的歌曲标题: ");
                int res = play_song_by_title(&manager, title);
                break;
            }
            case 5: {
                char path2export[300];
                get_user_input(path2export, sizeof(path2export), "请输入要导出的目标文件名: ");
                export_playlist(&manager, path2export);
                break;
            }
            case 6: {
                play_song_random(&manager);
                break;
            }
            case 7: {
                char title[100], artist[50], filepath[300];
                int position;
                get_user_input(title, sizeof(title), "请输入歌曲标题: ");
                get_user_input(artist, sizeof(artist), "请输入作者: ");
                get_user_input(filepath, sizeof(filepath), "请输入歌曲路径: ");
                printf("请输入歌曲插入位置: ");
                if (scanf("%d", &position) != 1) {
                    clear_input_buffer();
                    puts("无效位置，请输入整数");
                    break;
                }
                clear_input_buffer();
                if (insert_song_at(&manager, position, title, artist, filepath)) {
                    puts("歌曲已插入");
                }
                break;
            }
            case 8: {
                destroy_playlist(&manager);
                puts("播放列表已清空");
                break;
            }
            case 0: // 退出程序
                printf("感谢使用链表音乐播放器管理器!\n");
                break;

            default:
                printf("无效选择，请重新输入\n");
                break;
        }

        // 暂停，让用户看到结果
        if (choice != 0) {
            printf("\n按回车键继续...");
            getchar();
        }

    } while (choice != 0);

    // 清理内存
    // 退出时统一释放剩余节点，清空过的歌单也满足销毁入口约定。
    destroy_playlist(&manager);

    return 0;
}
