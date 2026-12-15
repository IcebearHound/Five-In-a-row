#ifndef _generate_moves_H

#define _generate_moves_H

#include <stdio.h>
#include <string.h>

typedef struct
{
    int x, y; // 落棋位置
} Move;

// 检查(x, y)位置附近敌方棋子数量
void neighbors(char board[SIZE][SIZE], int x, int y, int neighbor_range, int *enemy_count, int *neighbors_count)
{
    *enemy_count = 0;
    *neighbors_count = 0;

    for (int dx = -neighbor_range; dx <= neighbor_range; dx++)
    {
        for (int dy = -neighbor_range; dy <= neighbor_range; dy++)
        {
            int nx = x + dx, ny = y + dy;
            if (nx >= 0 && nx < SIZE && ny >= 0 && ny < SIZE)
            {
                if (board[nx][ny] == 'w')
                    (*enemy_count)++;
                if (board[nx][ny] != '0')
                    (*neighbors_count)++;
            }
        }
    }
}

// 生成走法
void generate_moves(char board[SIZE][SIZE], Move moves[SIZE * SIZE], int *num_moves, int neighbor_range)
{
    *num_moves = 0;
    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
        {
            if (board[i][j] == '0')
            {
                int enemy_count = 0;
                int neighbors_count = 0;
                neighbors(board, i, j, neighbor_range, &enemy_count, &neighbors_count);
                if (neighbors_count == 0 || enemy_count > 4)
                    continue;
                else
                {
                    moves[*num_moves].x = i;
                    moves[*num_moves].y = j;
                    (*num_moves)++;
                }
            }
        }
    }
}

void apply_black_move(char board[SIZE][SIZE], Move *move)
{
    board[move->x][move->y] = 'b'; // 黑棋落子
}
void apply_white_move(char board[SIZE][SIZE], Move *move)
{
    board[move->x][move->y] = 'w'; // 白棋落子
}
void undo_move(char board[SIZE][SIZE], Move *move)
{
    board[move->x][move->y] = '0'; // 撤销落子
}

#endif