// 用一条单向链表保存歌单。每首歌是一节节点，节点的 next 指向下一首；最后一首的 next 为空。
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// 歌曲节点结构体
// 每首歌都保存编号、标题、作者和音频路径。编号在创建时分配，后续插入或删除其他歌曲时不跟着位置变化。
typedef struct Song {
    int id;
    char title[100];
    char artist[50];
    char filepath[300];
    struct Song* next;
} Song;

// 播放列表管理器
typedef struct PlaylistManager{
    // head 指第一首，tail 指最后一首，current 记录当前选中的歌。空歌单的这三个指针都是空。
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
void play_audio(const char* filename){
    char command[512];
    // 先尝试打开指定文件，确认路径上的文件可以读取。这里的打开只做检查，真正播歌交给系统。
    FILE *mp3File = fopen(filename, "rb");
    if (!mp3File) {
        printf("无法打开文件 %s\n", filename);
        return;
    }
    else{
        printf("Founded File!!");
    }
    fclose(mp3File);
    // 把路径用引号括起来，避免普通空格把路径拆成多个参数。start 前面的空引号是窗口标题位置。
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
        // 这一行用前两个逗号分出歌名、作者和路径。读取宽度给每个字段留下一个结束符的位置。
        Song song = {0};
        int end = 0;
        if (sscanf(line, "%99[^,],%49[^,],%299[^\n]%n",
                   song.title, song.artist, song.filepath, &end) != 3
            || line[end] != '\0') {
            // 格式不对就关闭文件并停止。已经读入歌单的前几首会继续留在链表里。
            fprintf(stderr, "歌单格式错误：%s\n", line);
            fclose(file);
            return -1;
        }

        // song 是本次循环的临时数据。另申请一块内存做正式节点，下一轮换行后该节点仍然有效。
        Song* node = malloc(sizeof *node);
        if (node == NULL) {
            fclose(file);
            return -1;
        }

        *node = song;
        // 当前编号分配给本首歌，next_id 同时加 1，为下次添加做好准备。
        node->id = manager->next_id++;
        node->next = NULL;

        // 空链表就设置头指针，否则接到原来的尾节点后面
        // 空歌单中，新节点也是第一首。有其他歌时，把旧尾节点的 next 接到它；两种情况最后都把 tail 移到新节点。
        if (manager->tail == NULL) {
            manager->head = node;
        } else {
            manager->tail->next = node;
        }
        manager->tail = node;
        manager->song_count++;
        loaded++;
    }

    // 读不到下一行可能是正常到末尾，也可能是读取错误。这里用 ferror 区分，成功时返回实际加了几首。
    if (ferror(file)) {
        fclose(file);
        return -1;
    }
    fclose(file);
    return loaded;
}


// 初始化播放管理器
void init_playlist_manager(PlaylistManager* manager){
    manager->head = NULL;
    manager->tail = NULL;
    manager->current = NULL;
    manager->song_count = 0;
    manager->next_id = 1;
}

// 1. 在链表末尾添加歌曲
void add_song(PlaylistManager *manager, const char *title, const char *artist,
              const char *filepath)
{
    insert_song_at(manager, manager->song_count + 1, title, artist, filepath);
}

// 2. 显示播放列表
void display_playlist(PlaylistManager* manager) {
    Song* song = manager->head;

    while (song != NULL) {
        printf("%d. %s - %s (%s)\n",
               song->id, song->title, song->artist, song->filepath);
        song = song->next;
    }
}
// 3. 删除歌曲
int delete_songs_by_title(PlaylistManager* manager, const char* title) {
    // current_song 指正在检查的歌，prev_song 指它前面最后一首保留下来的歌。
    Song* prev_song = NULL;
    Song* current_song = manager->head;
    int deleted = 0;

    while (current_song != NULL) {
        // 记录下一首歌
        // 在删除之前先记住下一首的地址。释放当前节点之后，不能再从它取 next。
        Song* next_song = current_song->next;

        // 删除current指向的歌
        if (strcmp(current_song->title, title) == 0)
        {
            // 如果删第一首歌
            // 删第一首时把 head 移到下一首；删中间位置时，把前一首直接接到后一首。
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
            // 如果删的是最后一首，上一首就成为新的尾节点。删到一首也不剩时，头尾都会为空。
            if (current_song == manager->tail) {
                manager->tail = prev_song;
            }

            // 删掉当前选中的歌时，current 跟到下一首。没有下一首时，它也会变空。
            if (current_song == manager->current) {
                manager->current = next_song;
            }

            free(current_song);
            manager->song_count--;
            deleted++;
        } 
        else
        // 只有没删这一首时，才让 prev_song 跟上来，这样才能继续删连续出现的同名歌曲。
        {
            prev_song = current_song;
        }

        current_song = next_song;
    }

    return deleted;
}

// 4. 播放歌曲
int play_song_by_title(PlaylistManager* manager, const char* title) {
    // 从第一首起找标题，遇到第一个完全相同的就选中并调用播放器。返回 1 表示找到并发起了播放。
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
int export_playlist(PlaylistManager* manager, const char* filename) {
    // 用 w 打开会覆盖原来的文件，接下来按链表顺序一行写一首歌。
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
        // 按“歌名,作者,路径”写入，使同一文件之后还能被载入。编号和当前选中的歌曲保存在程序内存中。
        if (fprintf(file, "%s,%s,%s\n",
                    song->title, song->artist, song->filepath) < 0) {
            perror(filename);
            fclose(file);
            return -1;
        }
        exported++;
    }

    // 有些内容会先留在缓冲区，直到关闭文件才真正写出，所以关闭结果也需要检查。
    if (fclose(file) == EOF) {
        perror(filename);
        return -1;
    }

    // 返回保存的播放列表数目
    return exported;
}

// 6. 随机播放歌曲（非必做）
int play_song_random(PlaylistManager* manager) {
    if (manager->song_count == 0) {
        puts("播放列表为空");
        return 0;
    }

    // 歌曲数较多时，多取几次随机数以覆盖所有位置。
    // 可把多次 rand 的结果拼成更大的数，让可抽到的数覆盖更长的歌单。
    const unsigned long long base = RAND_MAX + 1ULL;
    unsigned long long random_value = (unsigned int)rand();
    for (unsigned long long range = base;
         range < (unsigned int)manager->song_count; range *= base) {
        random_value = random_value * base + (unsigned int)rand();
    }

    // 用随机值除以歌单长度取余，得到从 0 开始的位置，再从表头沿着 next 走这么多步。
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
int insert_song_at(PlaylistManager* manager, int position, const char* title, 
                   const char* artist, const char* filepath) {
    // 插入位置给用户看的编号从 1 开始。已有 n 首时，既能插到前 n 个位置，也能在第 n+1 位追加。
    if (position < 1 || position > manager->song_count + 1) {
        printf("插入位置必须在 1 到 %d 之间\n", manager->song_count + 1);
        return 0;
    }

    Song* node = malloc(sizeof *node);
    if (node == NULL) {
        fputs("分配歌曲节点失败\n", stderr);
        return 0;
    }

    // 把输入字符串复制到节点自己的字符数组里，菜单里的临时变量离开这次操作后，节点仍然保存着数据。
    snprintf(node->title, sizeof node->title, "%s", title);
    snprintf(node->artist, sizeof node->artist, "%s", artist);
    snprintf(node->filepath, sizeof node->filepath, "%s", filepath);
    node->id = manager->next_id++;

    // 插到第一位只需要让新节点连向旧表头，再把 head 改为新节点。
    if (position == 1) {
        node->next = manager->head;
        manager->head = node;
    } else {
        // 追加时可以直接用 tail。插到中间时，从 head 数到目标位置的前一个节点。
        Song* prev_song = manager->tail;
        if (position <= manager->song_count) {
            prev_song = manager->head;
            for (int i = 1; i < position - 1; i++) {
                prev_song = prev_song->next;
            }
        }
        // 先让新节点指向原来的下一首，再把前一首接到新节点。
        node->next = prev_song->next;
        prev_song->next = node;
    }

    // 如果新节点后面没有其他节点，它就是最后一首。插入空歌单的第一首也满足这个条件。
    if (node->next == NULL) {
        manager->tail = node;
    }
    manager->song_count++;
    return 1;
}

// 8. 销毁整个链表（非必做）
void destroy_playlist(PlaylistManager* manager) {
    Song* current = manager->head;
    while (current != NULL) {
        // 清空时先留好下一首的地址，再释放当前节点，直到链表里没有剩余节点。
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
void clear_input_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// 获取用户输入的字符串
void get_user_input(char* buffer, int size, const char* prompt) {
    printf("%s", prompt);
    // fgets 可以把带空格的名字整行读进来。读到的换行符会被去掉，避免影响匹配。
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
    // 程序启动时先设置随机数种子，再尝试从当前工作目录读取示例歌单。
    srand((unsigned int)time(NULL));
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
        // 这里清掉数字后面剩下的输入，下面各菜单项才能从新的一行开始读取标题或路径。
        clear_input_buffer();

        switch (choice) {
            case 1: {               // 添加歌曲
                char title[100], artist[50], filepath[300];
                float duration;

                get_user_input(title, sizeof(title), "请输入歌曲标题: ");
                get_user_input(artist, sizeof(artist), "请输入作者: ");
                get_user_input(filepath, sizeof(filepath), "请输入歌曲路径: ");
                // 这里在读完三项文本后又清理一次输入。如果上一次 fgets 已读到换行，这次清理会等下一行。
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
    destroy_playlist(&manager);

    return 0;
}
