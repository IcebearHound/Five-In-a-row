#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <limits.h>
#include "check_win.h"
#include "printBoard.h"
#include "generate_moves.h"
#include "evaluation.h"
#include "game_record.h"

int MAX_DEPTH = 2;
int neighbor_range = 1;

// 估价函数
long long int evaluate(char board[SIZE][SIZE], bool *check_win) // 这个函数会在估价同时返回游戏状态
{
    char fiveTuple[6] = {'\0'};
    int count;
    int score = 0;
    // 横向五元组
    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j <= SIZE - 5; j++)
        {
            count = 1;
            // 提取并检查横向五元组
            for (int k = 0; k < 5; k++)
            {
                fiveTuple[k] = board[i][j + k];
                if (k > 0 && fiveTuple[k] != '0' && fiveTuple[k] == fiveTuple[k - 1])
                    count++;
            }
            // printf("%s\n", fiveTuple);
            if (count == 5)
            {
                *check_win = true;
                return evaluation(fiveTuple);
            }
            else
                score = score + evaluation(fiveTuple);
        }
    }

    // 纵向五元组
    for (int i = 0; i <= SIZE - 5; i++)
    {
        for (int j = 0; j < SIZE; j++)
        {
            count = 0;
            // 提取并检查纵向五元组
            for (int k = 0; k < 5; k++)
            {
                fiveTuple[k] = board[i + k][j];
                if (k == 0)
                    count++;
                else if (fiveTuple[k] != '0' && fiveTuple[k] == fiveTuple[k - 1])
                    count++;
            }
            if (count == 5)
            {
                *check_win = true;
                return evaluation(fiveTuple);
            }
            else
                score = score + evaluation(fiveTuple);
        }
    }

    // 主对角线五元组
    for (int i = 0; i <= SIZE - 5; i++)
    {
        for (int j = 0; j <= SIZE - 5; j++)
        {
            count = 0;
            // 提取并检查主对角线五元组
            for (int k = 0; k < 5; k++)
            {
                fiveTuple[k] = board[i + k][j + k];
                if (k == 0)
                    count++;
                else if (fiveTuple[k] != '0' && fiveTuple[k] == fiveTuple[k - 1])
                    count++;
            }
            if (count == 5)
            {
                *check_win = true;
                return evaluation(fiveTuple);
            }
            else
                score = score + evaluation(fiveTuple);
        }
    }

    // 副对角线五元组
    for (int i = 0; i <= SIZE - 5; i++)
    {
        for (int j = 4; j < SIZE; j++)
        {
            count = 0;
            // 提取并检查副对角线五元组
            for (int k = 0; k < 5; k++)
            {
                fiveTuple[k] = board[i + k][j - k];
                if (k == 0)
                    count++;
                else if (fiveTuple[k] != '0' && fiveTuple[k] == fiveTuple[k - 1])
                    count++;
            }
            if (count == 5)
            {
                *check_win = true;
                return evaluation(fiveTuple);
            }
            else
                score = score + evaluation(fiveTuple);
        }
    }
    return score;
}

// 博弈论极大极小值搜索 alpha-beta剪枝算法
long long int alpha_beta(char board[SIZE][SIZE], int depth, int alpha, int beta, int maximizingPlayer)
{
    bool win = false;
    if (depth == 0)
    {
        return evaluate(board, &win);
    }
    Move moves[SIZE * SIZE]; // 假设最多有 SIZE * SIZE 个走法
    memset(moves, 0, sizeof(moves));
    int num_moves;
    generate_moves(board, moves, &num_moves, neighbor_range);

    if (num_moves == 0)
        return evaluate(board, &win);

    if (maximizingPlayer == 1)
    {
        int bestScore = INT_MIN;
        for (int i = 0; i < num_moves; i++)
        {
            {
                apply_black_move(board, &moves[i]);
                int score = check_win(board, moves[i].x, moves[i].y)
                                ? 1000000 : alpha_beta(board, depth - 1, alpha, beta, 0);
                undo_move(board, &moves[i]);
                bestScore = (score > bestScore) ? score : bestScore;
                alpha = (score > alpha) ? score : alpha;
                if (beta <= alpha)
                    break; // Beta 剪枝
            }
        }
        return bestScore;
    }
    else if (maximizingPlayer == 0)
    {
        int bestScore = INT_MAX;
        for (int i = 0; i < num_moves; i++)
        {
            {
                apply_white_move(board, &moves[i]);
                int score = check_win(board, moves[i].x, moves[i].y)
                                ? -10000000 : alpha_beta(board, depth - 1, alpha, beta, 1);
                undo_move(board, &moves[i]);
                bestScore = (score < bestScore) ? score : bestScore;
                beta = (score < beta) ? score : beta;
                if (beta <= alpha)
                {
                    break; // Alpha 剪枝
                }
            }
        }
        return bestScore;
    }
    else
    {
        printf("error\n");
        return 0;
    }
}

// AI函数：选择最优落子位置
void AI(char board[SIZE][SIZE], int *X, int *Y)
{
    time_t start, end;
    start = time(NULL);

    int bestScore = INT_MIN;
    int moveX = 0, moveY = 0;
    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
        {
            int enemy_count = 0;
            int neighbors_count = 0;
            neighbors(board, i, j, neighbor_range, &enemy_count, &neighbors_count);
            if (board[i][j] == '0' && neighbors_count != 0)
            {
                board[i][j] = 'b';
                bool win = check_win(board, i, j);

                if (win == true)
                {
                    board[i][j] = '0';
                    moveX = i;
                    moveY = j;
                    goto out;
                }
                int score = alpha_beta(board, MAX_DEPTH, INT_MIN, INT_MAX, 0);
                board[i][j] = '0'; // 回溯
                if (score > bestScore)
                {
                    bestScore = score;
                    moveX = i;
                    moveY = j;
                }
            }
        }
    }
out:
    end = time(NULL);
    printf("本次AI运算耗时%.0fs\n", difftime(end, start));
    *X = moveX;
    *Y = moveY;
}

bool read_move(int *x, int *y)
{
    printf("请输入列号和行号（x y）\n");
    int result = scanf("%d %d", x, y);
    if (result == EOF)
        return false;
    if (result != 2)
    {
        int c;
        do { c = getchar(); } while (c != '\n' && c != EOF);
        *x = -1;
    }
    return true;
}

void game_start(char board[15][15], int first_hand, char game_mode)
{
    int round = 0;
    unsigned long game_id = (unsigned long)time(NULL);
    game_record_initialize(game_mode, first_hand, game_id);
    int current = first_hand;
    int x;
    int y;
    bool win = false;
    char winner = '0';
    while (win == false)
    {
        x = -1;
        y = -1;
        // 人人对战
        if (game_mode == '0')
        {
            if (round >= 225)
            {
                printf("游戏结束，平局");
                break;
            }
            if (current == 0)
                printf("黑色出棋\n");
            else
                printf("白色出棋\n");
            if (!read_move(&x, &y))
                return;
            if (x < 0 || x > 14 || y < 0 || y > 14)
            {
                printf("落子失败，坐标非法\n");
            }
            else if (board[x][y] != '0')
            {
                printf("落子失败，此处已有棋子\n");
            }
            else if (current == 0)
            {
                board[x][y] = 'b';
                printf("黑棋下在%d %d\n", x, y);
                game_record(x, y);
                printBoard(board);
                win = check_win(board, x, y);
                current = 1 - current;
                round++;
            }
            else if (current == 1)
            {
                board[x][y] = 'w';
                printf("白棋下在%d %d\n", x, y);
                game_record(x, y);
                printBoard(board);
                win = check_win(board, x, y);
                current = 1 - current;
                round++;
            }
        }

        // 人白机黑
        if (game_mode == '2')
        {
            if (round >= 225)
            {
                printf("游戏结束，平局");
                break;
            }
            if (current == 1)
            {
                printf("白色出棋\n");
                if (!read_move(&x, &y))
                    return;
                if (x < 0 || x > 14 || y < 0 || y > 14)
                {
                    printf("落子失败，坐标非法\n");
                }
                else if (board[x][y] != '0')
                {
                    printf("落子失败，此处已有棋子\n");
                }
                else
                {
                    board[x][y] = 'w';
                    printf("白棋下在%d %d\n", x, y);
                    game_record(x, y);
                    printBoard(board);
                    win = check_win(board, x, y);
                    current = 1 - current;
                    round++;
                }
            }
            else if (current == 0)
            {
                printf("黑色[AI]出棋\n");
                if (round == 0)
                {
                    srand(time(NULL));
                    x = 6 + (5 * rand() / RAND_MAX);
                    y = 5 + (5 * rand() / RAND_MAX);
                }
                else
                    AI(board, &x, &y);
                board[x][y] = 'b';
                game_record(x, y);
                printf("黑棋下在%d %d\n", x, y);
                printBoard(board);
                win = check_win(board, x, y);
                current = 1 - current;
                round++;
            }
        }
    }
    if (win)
    {
        if (current == 1)
        {
            printf("游戏结束，黑色获胜，共计%d回合\n", round);
            winner = 'b';
        }
        else if (current == 0)
        {
            printf("游戏结束，白色获胜，共计%d回合\n", round);
            winner = 'w';
        }
    }
    game_record_finished(winner);
}

int main()
{
    printf("\033[0m"); // 重置颜色
    char game_mode = '0';
    char game_mode_temp = '\0';
    int first_hand = 0;
    int first_hand_temp = -1;
    char board[15][15];
    memset(board, '0', 15 * 15 * sizeof(char)); // 使用memset函数初始化棋盘；memset是将一段连续的内存空间初始化为指定的值的函数
    printf("\033[0m");
    printf(" ██████╗  ██████╗ ██████╗  █████╗ ███╗   ██╗ ██████╗ \n");
    printf("██╔════╝ ██╔═══██╗██╔══██╗██╔══██╗████╗  ██║██╔════╝ \n");
    printf("██║  ███╗██║   ██║██████╔╝███████║██╔██╗ ██║██║  ███╗\n");
    printf("██║   ██║██║   ██║██╔══██╗██╔══██║██║╚██╗██║██║   ██║\n");
    printf("╚██████╔╝╚██████╔╝██████╔╝██║  ██║██║ ╚████║╚██████╔╝\n");
    printf(" ╚═════╝  ╚═════╝ ╚═════╝ ╚═╝  ╚═╝╚═╝  ╚═══╝ ╚═════╝ \n");
    printf("\033[1;31m"); // 设置红色
    printf("#             欢迎来到Gobang五子棋游戏！            #\n");
    printf("                    版本号：1.2.0                    \n");
    printf("\033[0m");      // 重置颜色
    printf("\033[38;5;8m"); // 设为灰色
    printf("-----------------------------------------------------\n");

    printf("#                  按任意键开始游戏                 #\n");
    wait_key();
    printf("\n-------------------默认开启游戏记录------------------\n");
    printf("\033[0m"); // 重置颜色
    printf("----------------------请选择模式---------------------\n\"0\" PVP模式[玩家对战]\n\"2\" PVE模式[人白机黑]\n\"3\" 存档模式[回放/删除]\n\"4\" 创作者信息/程序说明\n");
    scanf(" %c", &game_mode_temp);
    if (game_mode_temp != '0' && game_mode_temp != '2' && game_mode_temp != '3' && game_mode_temp != '4')
    {
        printf("输入错误，游戏将退出");
        return 0;
    }
    else if (game_mode_temp == '3')
    {
        char playback_mode = '0';
        char playback_mode_temp = '0';
        std::vector<Save> saves;
        char playback_board[15][15];
        memset(playback_board, '0', 15 * 15 * sizeof(char));

        printf("\n请选择操作,cmd界面输入:\n\" 0 \" 查看存档\n\" 1 \" 删除存档\n\" 2 \" 回放存档\n");
        scanf(" %c", &playback_mode_temp);

        if (playback_mode_temp != '0' && playback_mode_temp != '1' && playback_mode_temp != '2')
        {
            printf("输入错误，游戏将退出");
            wait_key();
            return 0;
        }
        else
            playback_mode = playback_mode_temp;

        if (!game_record_load(saves))
            return 1;
        if (playback_mode == '0')
        {
            list_saves(saves);
            wait_key();
        }
        else if (playback_mode == '1')
            delete_saves(saves);
        else if (playback_mode == '2')
            playback(playback_board, saves);
        else
        {
            printf("输入错误，游戏将退出");
            wait_key();
            return 0;
        }
        return 0;
    }
    else if (game_mode_temp == '2')
    {
        printf("请选择难度,cmd界面输入:\n\"1\" 新手\n\"2\" 中级[推荐]\n\"3\" 大师\n\"4\" 非凡[算的很慢]\n");
        int difficulty = 0;
        scanf("%d", &difficulty);
        if (difficulty != 1 && difficulty != 2 && difficulty != 3 && difficulty != 4)
        {
            printf("输入错误，游戏将退出");
            wait_key();
            return 0;
        }
        else
        {
            MAX_DEPTH = difficulty;
            neighbor_range = (difficulty == 4) ? 2 : 1;
            game_mode = game_mode_temp;
        }
    }
    else if (game_mode_temp == '4')
    {
        printf("\033[1;31m");
        printf("\nGobang五子棋游戏 版本号 1.2.0\n");
        printf("创作者 IcebearHound\n");
        printf("\033[0m");
        printf("本程序遵循 MIT 开源许可证。\n");
        printf("输入列号和行号落子，范围均为 0 到 14，连续五子获胜。\n");
        printf("人机模式下 AI 执黑，使用极大极小搜索与 Alpha-Beta 剪枝。\n");
        printf("棋谱保存在当前目录的 record.csv 中，可在存档模式下回放。\n");
        wait_key();
        return 0;
    }
    else
        game_mode = game_mode_temp;
    printf("请选择先手颜色,cmd界面输入0代表黑色先手,1代表白色先手\n");
    scanf(" %d", &first_hand_temp);
    if (first_hand_temp != 0 && first_hand_temp != 1)
    {
        printf("输入错误，游戏将退出");
        wait_key();
        return 0;
    }
    else
        first_hand = first_hand_temp;
    // 游戏开始
    printBoard(board);
    game_start(board, first_hand, game_mode);
    wait_key();
    return 0;
}
