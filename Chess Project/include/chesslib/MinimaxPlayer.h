#pragma once

#include "Board.h"
#include "Move.h"

namespace chesslib {

class IPlayer {
public:
    virtual ~IPlayer() = default;

    // Получает копию текущей позиции и возвращает выбранный ход.
    //
    // Предусловие:
    //   board.side_to_move() — сторона данного игрока.
    //
    // Постусловие:
    //   Возвращённый ход должен быть легальным
    //   для переданной позиции.
    virtual Move choose_move(Board board) = 0;
};

} // namespace chesslib
