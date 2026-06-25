#include "Game.h"

Game::Game(GameMode mode)
    : mode_(mode),
    humanX_(CellState::X),
    humanO_(CellState::O),
    aiPlayer_(CellState::O) {
    reset();
}

void Game::reset() {
    board_.reset();
    currentPlayer_ = CellState::X;
    winner_ = CellState::Empty;
    gameOver_ = false;
    draw_ = false;
}

Board& Game::getBoard() {
    return board_;
}

const Board& Game::getBoard() const {
    return board_;
}

CellState Game::getCurrentPlayer() const {
    return currentPlayer_;
}

CellState Game::getWinner() const {
    return winner_;
}

bool Game::isGameOver() const {
    return gameOver_;
}

bool Game::isDraw() const {
    return draw_;
}

GameMode Game::getMode() const {
    return mode_;
}

HumanPlayer& Game::getHumanX() {
    return humanX_;
}

HumanPlayer& Game::getHumanO() {
    return humanO_;
}

AIPlayer& Game::getAIPlayer() {
    return aiPlayer_;
}

bool Game::makeMove(int row, int col) {
    if (gameOver_) {
        return false;
    }

    if (!board_.placeMark(row, col, currentPlayer_)) {
        return false;
    }

    if (checkWinner(currentPlayer_)) {
        winner_ = currentPlayer_;
        gameOver_ = true;
        return true;
    }

    if (board_.isFull()) {
        draw_ = true;
        gameOver_ = true;
        return true;
    }

    switchPlayer();
    return true;
}

bool Game::checkWinner(CellState mark) const {
    // TODO 4：
    // 判断横向、纵向、两条对角线是否有三个相同的 mark
    for (int r = 0; r < BOARD_SIZE; r++)
    {
        if (board_.getCell(r, 0) == mark &&
            board_.getCell(r, 1) == mark &&
            board_.getCell(r, 2) == mark)
            return true;
    }
    // 遍历三列
    for (int c = 0; c < BOARD_SIZE; c++)
    {
        if (board_.getCell(0, c) == mark &&
            board_.getCell(1, c) == mark &&
            board_.getCell(2, c) == mark)
            return true;
    }
    // 主对角线 (0,0)-(1,1)-(2,2)
    if (board_.getCell(0, 0) == mark &&
        board_.getCell(1, 1) == mark &&
        board_.getCell(2, 2) == mark)
        return true;
    // 副对角线 (0,2)-(1,1)-(2,0)
    if (board_.getCell(0, 2) == mark &&
        board_.getCell(1, 1) == mark &&
        board_.getCell(2, 0) == mark)
        return true;
    return false;
}

void Game::switchPlayer() {
    // TODO 5：
    // 在 X 和 O 之间切换当前玩家
    if (currentPlayer_ == CellState::X)
        currentPlayer_ = CellState::O;
    else
        currentPlayer_ = CellState::X;
}