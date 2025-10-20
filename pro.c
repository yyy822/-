#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#include <windows.h>

#define MAX_WORD_LEN 100
#define MAX_NAME_LEN 20
#define MAX_PASSWORD_LEN 20
#define MAX_WRONG_GUESSES 10
#define MAX_USERS 100
#define MAX_WORDS 1000
#define USER_FILE "user.txt"
#define WORDS_FILE "words.txt"
#define HELP_WORDS_FILE "help_words.txt"

// 颜色代码
#define COLOR_RESET "\033[0m"
#define COLOR_CYAN "\033[36m"
#define COLOR_GREEN "\033[32m"
#define COLOR_RED "\033[31m"
#define COLOR_YELLOW "\033[33m"
#define COLOR_BLUE "\033[34m"
#define COLOR_MAGENTA "\033[35m"
#define COLOR_WHITE "\033[37m"

// 用户结构体
typedef struct {
    char name[MAX_NAME_LEN];
    char password[MAX_PASSWORD_LEN];
    int total_time;      // 累计时间（秒）
    int best_time;       // 最佳成绩（秒）
    int games_played;    // 游戏总数
    int games_won;       // 赢的局数
} GamePlayer;

// 排行榜结构体
typedef struct {
    char name[MAX_NAME_LEN];
    int score;           // 用于排行：赢的局数
    int best_time;       // 最佳成绩
    int total_score;     // 竞赛得分
} Leaderboard;

// 全局变量
GamePlayer current_user;
int user_logged_in = 0;
GamePlayer all_users[MAX_USERS];
int user_count = 0;

// 函数声明
void load_users();
void save_users();
void show_main_menu();
void user_login();
void user_register();
void play_game();
void single_game();
void competition_mode();
void show_leaderboard();
void show_user_profile();
void save_leaderboard();
void load_words(char words[][MAX_WORD_LEN], int *word_count);
int is_valid_number(char *str);
int get_difficulty_level(int word_len);
void display_game_state(char *word, char *guessed, char *wrong_letters, int wrong_count, int chances_left);
char get_help();

// UI 函数
void clear_screen();
void print_header(const char *title);
void print_footer();
void print_box(const char *text);
void print_success(const char *msg);
void print_error(const char *msg);
void print_info(const char *msg);
void print_warning(const char *msg);
void print_separator();
void print_option(int num, const char *text);
void print_progress_bar(int current, int total);
void pause_game();
void print_title();

int main() {
    srand((unsigned)time(NULL));
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    load_users();
    
    int choice;
    while (1) {
        clear_screen();
        print_title();
        show_main_menu();
        printf("%s请选择: %s", COLOR_CYAN, COLOR_RESET);
        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            print_error("无效输入！请输入数字。");
            pause_game();
            continue;
        }
        
        switch (choice) {
            case 1:
                user_login();
                break;
            case 2:
                user_register();
                break;
            case 3:
                if (user_logged_in) {
                    play_game();
                } else {
                    print_error("请先登录！");
                    pause_game();
                }
                break;
            case 4:
                show_leaderboard();
                pause_game();
                break;
            case 5:
                if (user_logged_in) {
                    show_user_profile();
                    pause_game();
                }
                break;
            case 6:
                if (user_logged_in) {
                    user_logged_in = 0;
                    print_success("已登出。");
                    pause_game();
                }
                break;
            case 0:
                if (user_logged_in) {
                    save_users();
                }
                clear_screen();
                printf("\n");
                print_box("感谢使用 👋 \n再见！");
                printf("\n\n");
                exit(0);
            default:
                print_error("无效选择！");
                pause_game();
        }
    }
    return 0;
}

// 加载用户数据
void load_users() {
    FILE *fp = fopen(USER_FILE, "r");
    user_count = 0;
    
    if (fp == NULL) {
        printf("用户文件不存在，将创建新文件。\n");
        return;
    }
    
    while (fscanf(fp, "%s %s %d %d %d %d",
                  all_users[user_count].name,
                  all_users[user_count].password,
                  &all_users[user_count].total_time,
                  &all_users[user_count].best_time,
                  &all_users[user_count].games_played,
                  &all_users[user_count].games_won) == 6) {
        user_count++;
        if (user_count >= MAX_USERS) break;
    }
    
    fclose(fp);
}

// 保存用户数据
void save_users() {
    FILE *fp = fopen(USER_FILE, "w");
    if (fp == NULL) {
        printf("无法打开用户文件！\n");
        return;
    }
    
    for (int i = 0; i < user_count; i++) {
        fprintf(fp, "%s %s %d %d %d %d\n",
                all_users[i].name,
                all_users[i].password,
                all_users[i].total_time,
                all_users[i].best_time,
                all_users[i].games_played,
                all_users[i].games_won);
    }
    
    fclose(fp);
    printf("数据已保存。\n");
}

// 检查字符串是否为有效数字
int is_valid_number(char *str) {
    if (str == NULL || strlen(str) == 0) return 0;
    for (int i = 0; str[i]; i++) {
        if (!isdigit(str[i])) return 0;
    }
    return 1;
}

// 主菜单
void show_main_menu() {
    print_header("📚 单词猜测游戏主菜单");
    
    if (user_logged_in) {
        printf("%s欢迎回来，%s！%s\n\n", COLOR_GREEN, current_user.name, COLOR_RESET);
    }
    
    print_option(1, "登录账户");
    print_option(2, "注册新账户");
    
    if (user_logged_in) {
        print_option(3, "开始游戏");
        print_option(4, "查看排行榜");
        print_option(5, "个人资料");
        print_option(6, "登出");
    } else {
        print_option(4, "查看排行榜");
    }
    
    print_option(0, "退出程序");
    print_footer();
}

// 用户登录
void user_login() {
    clear_screen();
    print_header("🔐 用户登录");
    
    char name[MAX_NAME_LEN];
    char password[MAX_PASSWORD_LEN];
    
    printf("%s用户名:%s ", COLOR_CYAN, COLOR_RESET);
    scanf("%s", name);
    printf("%s密码:%s ", COLOR_CYAN, COLOR_RESET);
    scanf("%s", password);
    
    for (int i = 0; i < user_count; i++) {
        if (strcmp(all_users[i].name, name) == 0 && 
            strcmp(all_users[i].password, password) == 0) {
            strcpy(current_user.name, all_users[i].name);
            strcpy(current_user.password, all_users[i].password);
            current_user.total_time = all_users[i].total_time;
            current_user.best_time = all_users[i].best_time;
            current_user.games_played = all_users[i].games_played;
            current_user.games_won = all_users[i].games_won;
            user_logged_in = 1;
            print_success("✓ 登录成功！");
            pause_game();
            return;
        }
    }
    
    print_error("✗ 登录失败！用户名或密码错误。");
    pause_game();
}

// 用户注册
void user_register() {
    clear_screen();
    print_header("📝 用户注册");
    
    if (user_count >= MAX_USERS) {
        print_error("用户数已满！");
        pause_game();
        return;
    }
    
    char name[MAX_NAME_LEN];
    char password[MAX_PASSWORD_LEN];
    
    printf("%s新用户名:%s ", COLOR_CYAN, COLOR_RESET);
    scanf("%s", name);
    
    // 检查用户名是否已存在
    for (int i = 0; i < user_count; i++) {
        if (strcmp(all_users[i].name, name) == 0) {
            print_error("用户名已存在！");
            pause_game();
            return;
        }
    }
    
    printf("%s密码:%s ", COLOR_CYAN, COLOR_RESET);
    scanf("%s", password);
    
    strcpy(all_users[user_count].name, name);
    strcpy(all_users[user_count].password, password);
    all_users[user_count].total_time = 0;
    all_users[user_count].best_time = 0;
    all_users[user_count].games_played = 0;
    all_users[user_count].games_won = 0;
    user_count++;
    
    save_users();
    print_success("✓ 注册成功！请登录。");
    pause_game();
}

// 获取难度等级
int get_difficulty_level(int word_len) {
    if (word_len <= 5) return 1;      // 初级
    if (word_len <= 9) return 2;      // 中级
    return 3;                          // 高级
}

// 加载单词
void load_words(char words[][MAX_WORD_LEN], int *word_count) {
    FILE *fp = fopen(WORDS_FILE, "r");
    *word_count = 0;
    
    if (fp == NULL) {
        // 创建默认单词文件
        fp = fopen(WORDS_FILE, "w");
        fprintf(fp, "apple\nbanana\nprogramming\ncomputer\nstudent\n");
        fprintf(fp, "university\nelephant\nbeautiful\nabsolutely\n");
        fprintf(fp, "dog\ncat\nhouse\nwindow\ntechnology\n");
        fprintf(fp, "information\ncommunication\ndevelopment\n");
        fclose(fp);
        
        // 重新打开读取
        fp = fopen(WORDS_FILE, "r");
    }
    
    if (fp != NULL) {
        while (fscanf(fp, "%s", words[*word_count]) == 1) {
            (*word_count)++;
            if (*word_count >= MAX_WORDS) break;
        }
        fclose(fp);
    }
    
    if (*word_count == 0) {
        strcpy(words[0], "default");
        *word_count = 1;
    }
}

// 显示游戏状态
void display_game_state(char *word, char *guessed, char *wrong_letters, int wrong_count, int chances_left) {
    print_separator();
    printf("%s当前单词: %s%s\n", COLOR_YELLOW, guessed, COLOR_RESET);
    printf("%s错误猜测 (%d/%d): %s%s\n", COLOR_RED, wrong_count, MAX_WRONG_GUESSES, wrong_letters, COLOR_RESET);
    printf("%s剩余机会: %s", COLOR_BLUE, COLOR_RESET);
    
    // 显示进度条
    int remaining = MAX_WRONG_GUESSES - wrong_count;
    for (int i = 0; i < remaining; i++) printf("❤️  ");
    printf("\n");
    
    print_separator();
}

// 获取求助
char get_help() {
    char words[MAX_WORDS][MAX_WORD_LEN];
    int word_count;
    load_words(words, &word_count);
    
    // 随机选择一个单词中的字母
    int word_idx = rand() % word_count;
    char *word = words[word_idx];
    int letter_idx = rand() % strlen(word);
    
    printf("求助: 单词中有字母 '%c'\n", word[letter_idx]);
    return word[letter_idx];
}

// 单人游戏
void single_game() {
    clear_screen();
    print_header("🎮 单人游戏模式");
    
    char words[MAX_WORDS][MAX_WORD_LEN];
    int word_count;
    load_words(words, &word_count);
    
    if (word_count == 0) {
        print_error("没有可用的单词！");
        pause_game();
        return;
    }
    
    // 选择难度
    clear_screen();
    print_header("⭐ 选择难度");
    print_option(1, "初级 (1-5 字母)");
    print_option(2, "中级 (6-9 字母)");
    print_option(3, "高级 (10+ 字母)");
    print_footer();
    printf("%s请选择 (1-3):%s ", COLOR_CYAN, COLOR_RESET);
    
    char difficulty_str[10];
    scanf("%s", difficulty_str);
    
    if (!is_valid_number(difficulty_str)) {
        print_error("无效输入！");
        pause_game();
        return;
    }
    
    int difficulty = atoi(difficulty_str);
    if (difficulty < 1 || difficulty > 3) {
        print_error("无效选择！");
        pause_game();
        return;
    }
    
    // 筛选难度范围的单词
    char valid_words[MAX_WORDS][MAX_WORD_LEN];
    int valid_count = 0;
    
    for (int i = 0; i < word_count; i++) {
        int len = strlen(words[i]);
        if ((difficulty == 1 && len <= 5) ||
            (difficulty == 2 && len >= 6 && len <= 9) ||
            (difficulty == 3 && len >= 10)) {
            strcpy(valid_words[valid_count++], words[i]);
        }
    }
    
    if (valid_count == 0) {
        print_error("没有符合难度的单词！");
        pause_game();
        return;
    }
    
    // 选择单词
    char *word = valid_words[rand() % valid_count];
    int word_len = strlen(word);
    
    char guessed[MAX_WORD_LEN];
    for (int i = 0; i < word_len; i++) {
        guessed[i] = '_';
    }
    guessed[word_len] = '\0';
    
    char wrong_letters[MAX_WRONG_GUESSES + 1] = "";
    int wrong_count = 0;
    int chances_left = MAX_WRONG_GUESSES;
    int correct_count = 0;
    
    time_t start_time = time(NULL);
    int help_used = 0;
    
    clear_screen();
    printf("%s单词长度: %d 字母\n", COLOR_GREEN, word_len);
    printf("难度: %s\n", difficulty == 1 ? "初级 ✓" : (difficulty == 2 ? "中级 ✓" : "高级 ✓"));
    printf("最多可猜错 %d 次\n", COLOR_RESET, MAX_WRONG_GUESSES);
    printf("输入 'help' 获得一次求助机会\n");
    print_info("按 Enter 开始游戏...");
    
    while (1) {
        display_game_state(word, guessed, wrong_letters, wrong_count, chances_left);
        
        printf("%s猜一个字母 (或输入 'help' 求助):%s ", COLOR_CYAN, COLOR_RESET);
        char guess_str[10];
        scanf("%s", guess_str);
        
        // 检查是否输入求助命令
        if (strcmp(guess_str, "help") == 0) {
            if (help_used) {
                print_warning("求助已用过！");
                continue;
            }
            char hint = get_help();
            print_info("💡 求助提示已给出");
            help_used = 1;
            continue;
        }
        
        if (strlen(guess_str) != 1) {
            print_warning("请只输入一个字母！");
            continue;
        }
        
        char guess = tolower(guess_str[0]);
        
        if (!isalpha(guess)) {
            print_error("请输入字母！");
            continue;
        }
        
        // 检查是否已猜过
        int already_guessed = 0;
        for (int i = 0; i < word_len; i++) {
            if (guessed[i] == guess) {
                already_guessed = 1;
                break;
            }
        }
        if (already_guessed) {
            print_warning("已经猜过这个字母！");
            continue;
        }
        
        for (int i = 0; i < wrong_count; i++) {
            if (wrong_letters[i] == guess) {
                already_guessed = 1;
                break;
            }
        }
        if (already_guessed) {
            print_warning("已经猜过这个字母！");
            continue;
        }
        
        // 检查猜测
        int found = 0;
        for (int i = 0; i < word_len; i++) {
            if (tolower(word[i]) == guess) {
                guessed[i] = guess;
                found = 1;
                correct_count++;
            }
        }
        
        if (!found) {
            wrong_letters[wrong_count] = guess;
            wrong_count++;
            wrong_letters[wrong_count] = '\0';
            chances_left--;
            print_error("❌ 错误！");
        } else {
            print_success("✓ 正确！");
        }
        
        // 检查赢
        if (correct_count == word_len) {
            time_t end_time = time(NULL);
            int game_time = (int)(end_time - start_time);
            
            clear_screen();
            print_header("🎉 恭喜！");
            printf("%s成功猜出单词: %s%s\n", COLOR_GREEN, word, COLOR_RESET);
            printf("%s用时: %d 秒%s\n", COLOR_BLUE, game_time, COLOR_RESET);
            
            current_user.games_played++;
            current_user.games_won++;
            current_user.total_time += game_time;
            if (current_user.best_time == 0 || game_time < current_user.best_time) {
                current_user.best_time = game_time;
            }
            
            // 更新所有用户数据
            for (int i = 0; i < user_count; i++) {
                if (strcmp(all_users[i].name, current_user.name) == 0) {
                    all_users[i].games_played = current_user.games_played;
                    all_users[i].games_won = current_user.games_won;
                    all_users[i].total_time = current_user.total_time;
                    all_users[i].best_time = current_user.best_time;
                    break;
                }
            }
            
            save_users();
            pause_game();
            break;
        }
        
        // 检查输
        if (chances_left <= 0) {
            clear_screen();
            print_header("💔 游戏结束");
            printf("%s你输了。正确答案是: %s%s\n", COLOR_RED, word, COLOR_RESET);
            
            current_user.games_played++;
            
            // 更新所有用户数据
            for (int i = 0; i < user_count; i++) {
                if (strcmp(all_users[i].name, current_user.name) == 0) {
                    all_users[i].games_played = current_user.games_played;
                    all_users[i].games_won = current_user.games_won;
                    break;
                }
            }
            
            save_users();
            pause_game();
            break;
        }
    }
}

// 竞赛模式
void competition_mode() {
    clear_screen();
    print_header("⚡ 竞赛模式 - 60秒速战");
    print_info("规则: 在 60 秒内猜尽可能多的单词！");
    pause_game();
    
    char words[MAX_WORDS][MAX_WORD_LEN];
    int word_count;
    load_words(words, &word_count);
    
    int score = 0;
    time_t start_time = time(NULL);
    
    clear_screen();
    print_header("⏱️  竞赛开始！");
    
    while (time(NULL) - start_time < 60) {
        char *word = words[rand() % word_count];
        int word_len = strlen(word);
        
        char guessed[MAX_WORD_LEN];
        for (int i = 0; i < word_len; i++) {
            guessed[i] = '_';
        }
        guessed[word_len] = '\0';
        
        char wrong_letters[MAX_WRONG_GUESSES + 1] = "";
        int wrong_count = 0;
        int chances_left = 5;
        int correct_count = 0;
        
        int elapsed = (int)(time(NULL) - start_time);
        printf("%s⏱️  剩余时间: %d 秒 | 得分: %d%s\n", COLOR_YELLOW, 60 - elapsed, score, COLOR_RESET);
        printf("%s单词长度: %d 字母%s\n", COLOR_CYAN, word_len, COLOR_RESET);
        
        while (chances_left > 0 && correct_count < word_len && time(NULL) - start_time < 60) {
            display_game_state(word, guessed, wrong_letters, wrong_count, chances_left);
            
            printf("%s猜一个字母:%s ", COLOR_CYAN, COLOR_RESET);
            char guess_str[10];
            if (scanf("%s", guess_str) != 1) continue;
            
            if (strlen(guess_str) != 1 || !isalpha(guess_str[0])) continue;
            
            char guess = tolower(guess_str[0]);
            
            int already_guessed = 0;
            for (int i = 0; i < word_len; i++) {
                if (guessed[i] == guess) already_guessed = 1;
            }
            for (int i = 0; i < wrong_count; i++) {
                if (wrong_letters[i] == guess) already_guessed = 1;
            }
            if (already_guessed) continue;
            
            int found = 0;
            for (int i = 0; i < word_len; i++) {
                if (tolower(word[i]) == guess) {
                    guessed[i] = guess;
                    correct_count++;
                    found = 1;
                }
            }
            
            if (!found) {
                wrong_letters[wrong_count++] = guess;
                wrong_letters[wrong_count] = '\0';
                chances_left--;
            }
            
            if (time(NULL) - start_time >= 60) {
                print_warning("时间到！");
                break;
            }
        }
        
        if (correct_count == word_len) {
            score++;
            print_success("✓ 猜对了！");
            printf("%s当前得分: %d%s\n", COLOR_GREEN, score, COLOR_RESET);
        }
    }
    
    clear_screen();
    print_header("🏁 竞赛结束");
    printf("%s总得分: %d%s\n\n", COLOR_GREEN, score, COLOR_RESET);
    pause_game();
}

// 游戏菜单
void play_game() {
    int choice;
    while (1) {
        clear_screen();
        print_header("🎮 游戏模式选择");
        print_option(1, "单人游戏");
        print_option(2, "竞赛模式");
        print_option(0, "返回主菜单");
        print_footer();
        printf("%s请选择:%s ", COLOR_CYAN, COLOR_RESET);
        
        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            print_error("无效输入！");
            pause_game();
            continue;
        }
        
        switch (choice) {
            case 1:
                single_game();
                break;
            case 2:
                competition_mode();
                break;
            case 0:
                return;
            default:
                print_error("无效选择！");
                pause_game();
        }
    }
}

// 显示排行榜
void show_leaderboard() {
    clear_screen();
    print_header("🏆 排行榜（前5名）");
    
    if (user_count == 0) {
        print_warning("还没有用户！");
        return;
    }
    
    // 创建排行榜数组
    Leaderboard lb[MAX_USERS];
    for (int i = 0; i < user_count; i++) {
        strcpy(lb[i].name, all_users[i].name);
        lb[i].score = all_users[i].games_won;
        lb[i].best_time = all_users[i].best_time;
    }
    
    // 按得分排序
    for (int i = 0; i < user_count - 1; i++) {
        for (int j = 0; j < user_count - i - 1; j++) {
            if (lb[j].score < lb[j + 1].score) {
                Leaderboard temp = lb[j];
                lb[j] = lb[j + 1];
                lb[j + 1] = temp;
            }
        }
    }
    
    print_separator();
    printf("%s%-6s %-15s %s %s %s\n", COLOR_YELLOW, "排名", "用户名", "赢局数", "最佳成绩(秒)", COLOR_RESET);
    print_separator();
    
    for (int i = 0; i < (user_count < 5 ? user_count : 5); i++) {
        char medal[10];
        if (i == 0) strcpy(medal, "🥇");
        else if (i == 1) strcpy(medal, "🥈");
        else if (i == 2) strcpy(medal, "🥉");
        else strcpy(medal, "  ");
        
        printf("%s %s %-15s %d        %d%s\n", medal, COLOR_CYAN, lb[i].name, lb[i].score, lb[i].best_time, COLOR_RESET);
    }
    print_separator();
}

// 显示个人资料
void show_user_profile() {
    clear_screen();
    print_header("👤 个人资料");
    print_separator();
    printf("%s用户名: %s%s\n", COLOR_CYAN, current_user.name, COLOR_RESET);
    printf("%s总游戏数: %d%s\n", COLOR_YELLOW, current_user.games_played, COLOR_RESET);
    printf("%s赢的局数: %d%s\n", COLOR_GREEN, current_user.games_won, COLOR_RESET);
    
    if (current_user.games_played > 0) {
        float win_rate = (float)current_user.games_won / current_user.games_played * 100;
        printf("%s胜率: %.2f%%%s\n", COLOR_BLUE, win_rate, COLOR_RESET);
    }
    
    printf("%s最佳成绩: %d 秒%s\n", COLOR_MAGENTA, current_user.best_time, COLOR_RESET);
    printf("%s累计时间: %d 秒%s\n", COLOR_CYAN, current_user.total_time, COLOR_RESET);
    print_separator();
}

// 保存排行榜
void save_leaderboard() {
    // 实现保存排行榜到文件
    // 这里可以扩展功能
}

// ============ UI 辅助函数 ============

void clear_screen() {
    system("cls");
}

void print_title() {
    printf("\n");
    printf("%s╔══════════════════════════════════════════════════════════════╗%s\n", COLOR_CYAN, COLOR_RESET);
    printf("%s║        🌟 欢迎来到英文单词猜测游戏 🌟                      ║%s\n", COLOR_MAGENTA, COLOR_RESET);
    printf("%s║                                                              ║%s\n", COLOR_CYAN, COLOR_RESET);
    printf("%s║  让我们来挑战你的英文单词知识吧！                            ║%s\n", COLOR_YELLOW, COLOR_RESET);
    printf("%s╚══════════════════════════════════════════════════════════════╝%s\n", COLOR_CYAN, COLOR_RESET);
    printf("\n");
}

void print_header(const char *title) {
    printf("\n%s╔═══════════════════════════════════════════════════════════════╗%s\n", COLOR_CYAN, COLOR_RESET);
    printf("%s║ %s%-61s%s ║%s\n", COLOR_BLUE, COLOR_YELLOW, title, COLOR_BLUE, COLOR_RESET);
    printf("%s╚═══════════════════════════════════════════════════════════════╝%s\n", COLOR_CYAN, COLOR_RESET);
}

void print_footer() {
    printf("%s═══════════════════════════════════════════════════════════════%s\n", COLOR_CYAN, COLOR_RESET);
}

void print_separator() {
    printf("%s───────────────────────────────────────────────────────────────%s\n", COLOR_CYAN, COLOR_RESET);
}

void print_box(const char *text) {
    printf("%s╔═══════════════════════════════════════════════════════════════╗%s\n", COLOR_GREEN, COLOR_RESET);
    printf("%s║ %s%-61s%s ║%s\n", COLOR_GREEN, COLOR_YELLOW, text, COLOR_GREEN, COLOR_RESET);
    printf("%s╚═══════════════════════════════════════════════════════════════╝%s\n", COLOR_GREEN, COLOR_RESET);
}

void print_success(const char *msg) {
    printf("%s✓ %s%s\n", COLOR_GREEN, msg, COLOR_RESET);
}

void print_error(const char *msg) {
    printf("%s✗ %s%s\n", COLOR_RED, msg, COLOR_RESET);
}

void print_info(const char *msg) {
    printf("%sℹ %s%s\n", COLOR_BLUE, msg, COLOR_RESET);
}

void print_warning(const char *msg) {
    printf("%s⚠ %s%s\n", COLOR_YELLOW, msg, COLOR_RESET);
}

void print_option(int num, const char *text) {
    printf("%s  [%d]  %s%s\n", COLOR_YELLOW, num, text, COLOR_RESET);
}

void print_progress_bar(int current, int total) {
    int percentage = (current * 100) / total;
    printf("%s[", COLOR_BLUE);
    for (int i = 0; i < 20; i++) {
        if (i < (percentage / 5)) {
            printf("%s█", COLOR_GREEN);
        } else {
            printf("%s░", COLOR_CYAN);
        }
    }
    printf("%s] %d%%%s\n", COLOR_BLUE, percentage, COLOR_RESET);
}

void pause_game() {
    printf("\n%s按 Enter 继续...%s", COLOR_YELLOW, COLOR_RESET);
    getchar();
    getchar();
}
