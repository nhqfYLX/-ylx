#include "Player.h"
#include <iostream>
#include <limits>
using namespace std;
Player::Player(CellState mark) : mark_(mark) {}

CellState Player::getMark() const {
    return mark_;
}

HumanPlayer::HumanPlayer(CellState mark) : Player(mark) {}

std::pair<int, int> HumanPlayer::play(const Board& board) {
    // TODO 2：
    // 1. 从命令行输入 row 和 col
    // 2. 如果输入非法，需要清理输入流
    // 3. 返回玩家输入的坐标
    int row, col;
    while (true)
    {
        cout << "请输入落子坐标（行 列，空格分隔，0~2）：";
        if (!(cin >> row >> col))
        {
            // 输入非数字，清空错误标记并丢弃缓存
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "输入格式错误，请输入两个数字！\n";
            continue;
        }
        // 清空本行剩余字符
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        // 先返回，合法性校验交给上层GameController
        return { row, col };
    }
}

AIPlayer::AIPlayer(CellState mark) : Player(mark) {}

std::pair<int, int> AIPlayer::play(const Board& board) {
    // TODO 3：
    // 简单 AI：从左到右、从上到下寻找第一个空格
    for (int r = 0; r < BOARD_SIZE; r++)
    {
        for (int c = 0; c < BOARD_SIZE; c++)
        {
            if (board.isEmpty(r, c))
            {
                return { r, c };
            }
        }
    }
    // 无空位（理论不会走到）
    return { -1, -1 };
}