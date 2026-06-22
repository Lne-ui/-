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
    for (int i = 0; i < BOARD_SIZE; ++i) {
        bool rowWin = true;
        bool colWin = true;

        for (int j = 0; j < BOARD_SIZE; ++j) {
            if (board_.getCell(i, j) != mark) {
                rowWin = false;
            }

            if (board_.getCell(j, i) != mark) {
                colWin = false;
            }
        }

        if (rowWin || colWin) {
            return true;
        }
    }

    bool mainDiagonalWin = true;
    bool antiDiagonalWin = true;

    for (int i = 0; i < BOARD_SIZE; ++i) {
        if (board_.getCell(i, i) != mark) {
            mainDiagonalWin = false;
        }

        if (board_.getCell(i, BOARD_SIZE - 1 - i) != mark) {
            antiDiagonalWin = false;
        }
    }

    return mainDiagonalWin || antiDiagonalWin;
}

void Game::switchPlayer() {
    currentPlayer_ = currentPlayer_ == CellState::X ? CellState::O : CellState::X;
}
