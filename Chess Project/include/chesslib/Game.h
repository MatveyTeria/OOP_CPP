#pragma once

#include <array>
#include <memory>

#include "Board.h"
#include "IPlayer.h"

namespace chesslib {

class Game {
public:
    // Создаёт новую партию с заданной начальной позицией.
    // Game принимает владение обоими игроками.
    // white_player — игрок за белых.
    // black_player — игрок за чёрных.
    Game(
        std::unique_ptr<IPlayer> white_player,
        std::unique_ptr<IPlayer> black_player,
        Board initial_board = Board::start_position()
    );

    // Выполняет один ход текущего игрока.
    // Возвращает выполненный ход.
    Move play_turn();

    // Возвращает текущую позицию только для чтения.
    const Board& board() const noexcept;

    // Возвращает true, если сейчас ход белых.
    bool is_white_turn() const noexcept;

private:
    static constexpr std::size_t color_index(Color color) noexcept {
        return static_cast<std::size_t>(color);
    }

private:
    Board board_;

    // Индекс 0 — белые, индекс 1 — чёрные.
    std::array<std::unique_ptr<IPlayer>, 2> players_;
};

} // namespace chesslib
