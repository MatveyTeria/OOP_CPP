#include "chesslib/Game.h"

#include <stdexcept>
#include <utility>

namespace chesslib {

using MoveCallback = std::function<void(Move)>;

Game::Game(
    std::unique_ptr<IPlayer> white_player,
    std::unique_ptr<IPlayer> black_player,
    Board initial_board
)
    : board_(std::move(initial_board)),
      players_{
          std::move(white_player),
          std::move(black_player)
      }
{
    if (!players_[color_index(Color::White)]) {
        throw std::invalid_argument(
            "Game: white player cannot be null"
        );
    }

    if (!players_[color_index(Color::Black)]) {
        throw std::invalid_argument(
            "Game: black player cannot be null"
        );
    }
}

Move Game::play_turn() {
    const Color current_color = board_.side_to_move();

    IPlayer& player = *players_[color_index(current_color)];

    // Игрок получает собственную копию позиции.
    player.request_move(board_, );

    // Применяем выбранный ход к основной позиции.
    board_ = board_.make_move(move);

    return move;
}

const Board& Game::board() const noexcept {
    return board_;
}

bool Game::is_white_turn() const noexcept {
    return board_.side_to_move() == Color::White;
}

} // namespace chesslib
