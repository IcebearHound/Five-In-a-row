#ifndef _printBoard_H

#define _printBoard_H

#include <stdio.h>
#include <string.h>
#define SIZE 15
void printBoard(char board[SIZE][SIZE])
{
    // 打印列号
    printf("   ");
    for (int i = 0; i < 10; i++)
    {
        printf("%2d  ", i);
    }
    printf(" ");
    for (int i = 10; i < 15; i++)
    {
        printf("%2d  ", i);
    }
    printf("\n");

    // 打印顶部边框
    printf("  ");
    for (int i = 0; i < SIZE; i++)
    {
        printf("+---");
    }
    printf("+\n");

    for (int i = 0; i < SIZE; i++)
    {
        printf("%2d", i); // 打印行号
        for (int j = 0; j < SIZE; j++)
        {
            if (board[j][i] == 'b')
            {
                printf("| ○ "); // 打印黑色棋子
            }
            else if (board[j][i] == 'w')
            {
                printf("| ● "); // 打印白色棋子
            }
            else
            {
                printf("|   "); // 打印空白位置
            }
        }
        printf("|\n");

        // 打印分隔线
        printf("  ");
        for (int j = 0; j < SIZE; j++)
        {
            printf("+---");
        }
        printf("+\n");
    }

    printf("\n");
}

#endif
