#ifndef CHECK_WIN_H
#define CHECK_WIN_H

// 只检查经过最后一手的四条线，遇到空位、异色或边界就停止。
bool check_win(char board[15][15], int x, int y)
{
    const int directions[][2] = {{1, 0}, {0, 1}, {1, 1}, {1, -1}};
    if (x < 0 || x >= 15 || y < 0 || y >= 15 || board[x][y] == '0')
        return false;
    for (const auto &direction : directions)
    {
        int count = 1;
        for (int sign = -1; sign <= 1; sign += 2)
        {
            for (int step = 1; step <= 4; ++step)
            {
                int nx = x + sign * step * direction[0];
                int ny = y + sign * step * direction[1];
                if (nx < 0 || nx >= 15 || ny < 0 || ny >= 15 || board[nx][ny] != board[x][y])
                    break;
                ++count;
            }
        }
        if (count >= 5)
            return true;
    }
    return false;
}

#endif
