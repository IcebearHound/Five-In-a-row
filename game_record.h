#ifndef _game_record_H

#define _game_record_H

#include "printBoard.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <conio.h>
#include <io.h>
#include <vector>

void wait_key()
{
    if (_isatty(_fileno(stdin)))
        _getch();
}

void replace_spaces(char *str)
{
    char *i = str;
    while (*i != '\0')
    {
        if (*i == ' ')
            *i = '_';
        i++;
    }
}

void game_record_initialize(char game_mode, int first_hand, unsigned long game_id)
{
    FILE *file = fopen(".\\record.csv", "a+"); // 以追加读写模式打开文件
    if (file == NULL)
    {
        perror("无法打开文件");
        wait_key();
        return;
    }
    // 写入表头
    time_t timeValue = 0;
    char *game_time = NULL;
    timeValue = time(NULL);
    game_time = ctime(&timeValue);
    replace_spaces(game_time);
    fprintf(file, "\nGameID:%lu;GameTime:%sGameMode:%c;FirstHand:%d", game_id, game_time, game_mode, first_hand);
    fprintf(file, "$%c,%d$", game_mode, first_hand); // 使用$标识记录开始
    fclose(file);                                    // 关闭文件
}

void game_record(int x, int y)
{
    FILE *file = fopen(".\\record.csv", "a+"); // 以追加读写模式打开文件
    if (file == NULL)
    {
        perror("无法打开文件");
        wait_key();
        return;
    }
    // 写入游戏记录
    char X, Y;
    if (x < 10)
        X = '0' + x;
    else
        X = 'a' + x - 10;
    if (y < 10)
        Y = '0' + y;
    else
        Y = 'a' + y - 10;
    fprintf(file, "`%c,%c", X, Y);
    fclose(file); // 关闭文件
}

void game_record_finished(char winner)
{
    FILE *file = fopen(".\\record.csv", "a+"); // 以追加读写模式打开文件
    if (file == NULL)
    {
        perror("无法打开文件");
        wait_key();
        return;
    }
    fprintf(file, "@%c@", winner); // 使用@标识记录结束
    fclose(file);
}

struct Save
{
    char header[52];
    char moves[1000];
};

bool game_record_load(std::vector<Save> &saves)
{
    FILE *file = fopen(".\\record.csv", "a+");
    if (file == NULL)
    {
        perror("无法打开文件");
        return false;
    }

    rewind(file);
    Save entry = {};
    while (fscanf(file, "%51s", entry.header) == 1)
    {
        if (strncmp(entry.header, "GameID:", 7) != 0 || fscanf(file, "%999s", entry.moves) != 1 ||
            strncmp(entry.moves, "GameMode:", 9) != 0)
        {
            printf("存档数据损坏\n");
            fclose(file);
            return false;
        }
        saves.push_back(entry);
    }
    bool ok = !ferror(file);
    fclose(file);
    return ok;
}

// 沿用原版的九局列表，但查看和删除单局都不清空更早的存档。
int list_saves(const std::vector<Save> &saves)
{
    int count = (int)saves.size();
    int first = count > 9 ? count - 9 : 0;
    printf("\n存档列表如下:\n");
    if (saves.empty())
        printf("暂无存档\n");
    for (int i = first; i < count; i++)
        printf("%d %s\n", i - first + 1, saves[i].header);
    return first;
}

int choose_saves(const std::vector<Save> &saves)
{
    int first = list_saves(saves);
    if (saves.empty())
        return -1;
    printf("\n请输入存档序号: ");
    int choose;
    if (scanf("%d", &choose) != 1 || choose < 1 || choose > (int)saves.size() - first)
    {
        printf("存档序号无效\n");
        return -1;
    }
    return first + choose - 1;
}

void delete_saves(std::vector<Save> &saves)
{
    int index = choose_saves(saves);
    if (index < 0)
        return;
    FILE *file = fopen(".\\record.csv", "w");
    if (file == NULL)
    {
        perror("无法打开文件");
        return;
    }
    saves.erase(saves.begin() + index);
    for (const Save &save : saves)
        fprintf(file, "%s\n%s\n", save.header, save.moves);
    if (fclose(file) != 0)
    {
        perror("存档写入失败");
        return;
    }
    printf("\n存档已删除\n");
    list_saves(saves);
    wait_key();
}

int decode_coordinate(char value)
{
    if (value >= '0' && value <= '9')
        return value - '0';
    if (value >= 'a' && value <= 'e')
        return value - 'a' + 10;
    return -1;
}

void playback(char playback_board[15][15], const std::vector<Save> &saves)
{
    int index = choose_saves(saves);
    if (index < 0)
        return;
    const char *temp = saves[index].moves;
    const char *start = strchr(temp, '$');
    if (!start || strlen(start) < 5 || start[2] != ',' || start[4] != '$' ||
        (start[3] != '0' && start[3] != '1'))
    {
        printf("存档数据损坏\n");
        return;
    }
    printf("\n游戏模式：%c 先手：%c\n", start[1], start[3]);
    int current = start[3] - '0';
    for (const char *move = start + 5; *move && *move != '@'; move += 4)
    {
        if (strlen(move) < 4 || *move != '`' || move[2] != ',')
        {
            printf("存档数据损坏\n");
            return;
        }
        int x = decode_coordinate(move[1]);
        int y = decode_coordinate(move[3]);
        if (x < 0 || y < 0 || playback_board[x][y] != '0')
        {
            printf("存档数据损坏\n");
            return;
        }
        playback_board[x][y] = current == 0 ? 'b' : 'w';
        printf("%s棋下在%d,%d\n", current == 0 ? "黑" : "白", x, y);
        printBoard(playback_board);
        current = 1 - current;
        printf("按任意键播放下一步\n");
        wait_key();
    }
    printf("回放完毕\n");
    wait_key();
}

#endif
