#include "GameController.h"
#include <iostream>

GameController::GameController(GameMode mode)
    : game_(mode) {}

void GameController::run() {
    while (!game_.isGameOver()) {
        view_.draw(game_);
        handleTurn();
    }

    view_.draw(game_);
}

void GameController::handleTurn() {
    while (!game_.isGameOver()) {
        Player* player = nullptr;

        if (game_.getMode() == GameMode::HumanVsAI
            && game_.getCurrentPlayer() == CellState::O) {
            player = &game_.getAIPlayer();
        }
        else if (game_.getCurrentPlayer() == CellState::X) {
            player = &game_.getHumanX();
        }
        else {
            player = &game_.getHumanO();
        }

        const auto [row, col] = player->play(game_.getBoard());

        if (game_.makeMove(row, col)) {
            return;
        }

        std::cout << "落子失败，请输入棋盘范围内的空位置。\n";
    }
}
